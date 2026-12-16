MONITOR DE SENSORES
Programação II · Engenharia Electrónica · UNISOM · docente: dr. Daniel Gimo
Grupo: ______  Membros: ______________________________________

1. O QUE FAZ
Programa em C que gere sensores de temperatura, recebe as leituras enviadas pelo microcontrolador,
calcula estatísticas, gera alarmes e grava relatórios.

2. COMPILAR E EXECUTAR
Com gcc (MinGW no Windows):
    gcc -Wall -Wextra -std=c99 -g main.c entrada.c erros.c sensor.c fila.c pilha.c estatisticas.c pesquisa.c ordenacao.c ficheiros.c monitor.c -o monitor
    gcc -Wall -Wextra -std=c99 -g testes.c erros.c sensor.c fila.c pilha.c estatisticas.c pesquisa.c ordenacao.c ficheiros.c monitor.c -o testes -lm
Ou, se tiver make:  make   (cria "monitor" e "testes")

Executar o programa:   ./monitor                      (usa sensores.csv e leituras.csv)
                       ./monitor outros.csv novas.csv (sensores e leituras à escolha)
Executar os testes:    ./testes                       (deve mostrar "Todos os testes passaram")
No Windows use monitor.exe e testes.exe.

3. FICHEIROS DE DADOS (separador ';', ponto como separador decimal)
sensores.csv   id;nome;limite        ex.: 3;Sala de Servidores;27.5
leituras.csv   id;hora;valor         ex.: 3;14;27.7   (hora de 0 a 23)
A primeira linha pode ser o cabeçalho (id;...). Linhas em branco são ignoradas.
Linhas inválidas (formato, hora fora de 0-23, valor fora de -55 a 150 °C, id repetido, sensor
desconhecido) são contadas e saltadas, sem terminar o programa.
Incluídos: sensores.csv e leituras.csv (120 leituras, 5 sensores x 24 horas, com alarmes) e
leituras_invalidas.csv (para testar a rejeição de linhas inválidas).
Gerados pelo programa: relatorio.txt (opção 12) e alarmes.log (acrescentado a cada alarme;
formato id;nome;hora;valor;limite).

4. MENU
 1 Carregar sensores        7 Estatísticas por sensor (média, mínimo, máximo)
 2 Inserir sensor           8 Ver alarme mais recente (peek)
 3 Remover sensor           9 Retirar alarme mais recente (pop)
 4 Listar sensores         10 Pesquisar sensor por id (pesquisa binária)
 5 Guardar sensores        11 Listar sensores por média (ordenação)
 6 Carregar e processar    12 Gravar relatorio.txt
   leituras                 0 Sair (liberta a memória)
Sequência típica: 1, 6, 7, 8, 11, 12.

5. ORGANIZAÇÃO DO CÓDIGO (um módulo por responsabilidade)
main.c            menu e fluxo (curto: só menu e chamadas)
monitor.h/.c      junta tudo: lê leituras -> fila -> matriz -> alarmes
sensor.h/.c       lista ligada de sensores, ordenada por id          (Aula 3)
fila.h/.c         fila circular de leituras                          (Aula 4)
pilha.h/.c        pilha de alarmes                                   (Aula 4)
estatisticas.h/.c matriz sensor x hora; média, mínimo, máximo recursivo (Aulas 2 e 5)
pesquisa.h/.c     pesquisa binária                                   (Aula 6)
ordenacao.h/.c    ordenação por inserção (por média)                 (Aulas 6 e 7)
ficheiros.h/.c    CSV, alarmes.log, relatorio.txt                    (Aula 8)
entrada.h/.c      leitura validada do teclado                        (Aula 9)
erros.h/.c        enum Erro e mensagens                              (Aula 9)
config.h          constantes (MAX_SENSORES, HORAS, limites de temperatura)
testes.c          todos os assert, compila sem o menu

6. DECISÕES DE PROJECTO
- Fila circular (FILA_MAX = 32): o ficheiro de leituras faz o papel do microcontrolador. Cada leitura
  entra na fila; quando a fila enche, é esvaziada (processada pela ordem de chegada) antes de
  continuar a ler. Com 120 leituras isto acontece várias vezes e os índices dão a volta.
- Matriz float[MAX_SENSORES][HORAS] (20 x 24) com uma matriz de inteiros "tem" que marca as horas com
  leitura; a média, o mínimo e o máximo só usam essas horas. Cada sensor tem uma linha atribuída ao
  ser inserido; ao remover o sensor a linha é limpa e pode ser reutilizada.
- Se houver duas leituras da mesma hora para o mesmo sensor, a mais recente substitui a anterior.
- Há alarme quando valor > limite do sensor. O alarme vai para a pilha (o topo é o mais recente) e
  é acrescentado a alarmes.log. Retirar da pilha não apaga o log (é o histórico).
- A pilha tem 500 posições; se encher, o alarme continua a ser gravado no log e é contado como "perdido".
- O máximo de cada sensor é calculado por maxRecursivo (caso base: 0 elementos); o mínimo e a média
  usam ciclos.
- A lista de sensores está sempre ordenada por id. Para a pesquisa binária copia-se os ids para um
  array (O(n)) e pesquisa-se nesse array (O(log n)); com n <= 20 é irrelevante, mas é a razão pela
  qual a lista se mantém ordenada.
- Ordenação por inserção, por média decrescente; sensores sem leituras ficam no fim; é estável.
- Erros: fopen e malloc são sempre verificados; as funções devolvem códigos do enum Erro; a entrada
  do utilizador é validada (inteiros, reais e texto sem ';').
- Memória: cada malloc tem o seu free (sensorLibertar no fim). Verificado com -fsanitize=address.

7. COMPLEXIDADE (n = número de sensores, L = número de leituras, H = 24 horas)
Inserir sensor (lista ordenada, verifica id repetido)         O(n)
Remover sensor / listar sensores / pesquisar na lista         O(n)
enfileirar, desenfileirar                                     O(1)
push, pop, peek                                               O(1)
Guardar uma leitura na matriz                                 O(1)
Processar uma leitura (procurar o sensor na lista)            O(n)
Processar todas as leituras                                   O(L x n)
Média, mínimo e máximo recursivo de um sensor                 O(H) (H fixo)
Estatísticas de todos os sensores                             O(n x H)
Pesquisa binária por id                                       O(log n)  (+ O(n) a copiar os ids)
Ordenar por média (inserção)                                  melhor O(n), pior O(n^2)
Gravar relatorio.txt                                          O(n)
Registar um alarme em alarmes.log                             O(1)

8. TESTES (testes.c, 100% com assert)
Lista (vazia, um nó, primeiro, último, inexistente, duplicado, cheia, reutilização de linha),
fila (FIFO, cheia, vazia, volta dos índices), pilha (LIFO, underflow, overflow, peek),
matriz e estatísticas (sem leituras, substituição, negativos, horas sem leitura, máximo recursivo),
pesquisa binária (encontrado, ausente, extremos, vazio), ordenação (desordenado, ordenado, inversa,
repetidos, negativos, sem leituras), ficheiros (inexistente, linhas inválidas, ida e volta,
alarmes.log, relatório) e o fluxo completo do monitor (leituras -> fila -> matriz -> alarmes).
Os testes criam e apagam os seus próprios ficheiros temporários.

9. LIMITAÇÕES
- Máximo de 20 sensores e 24 horas por sensor.
- Valores decimais com ponto (14.5), não com vírgula.
- Linhas com mais de 255 caracteres contam como inválidas.
