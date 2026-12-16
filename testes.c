/* testes.c - todos os assert do projecto (compila sem o menu) */
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <assert.h>
#include "monitor.h"
#include "ficheiros.h"
#include "ordenacao.h"
#include "pesquisa.h"

#define T_SENSORES "teste_sensores.csv"
#define T_LEITURAS "teste_leituras.csv"
#define T_LOG      "teste_alarmes.log"
#define T_RELAT    "teste_relatorio.txt"

static int iguais(float a, float b) { return fabs(a - b) < 0.001; }

static int contarLinhas(const char *nome) {
    FILE *f = fopen(nome, "r");
    char linha[256];
    int n = 0;
    if (f == NULL) return -1;
    while (fgets(linha, sizeof(linha), f) != NULL) n++;
    fclose(f);
    return n;
}

/* ---------- lista de sensores ---------- */
static void testeLista(void) {
    Sensor *l = NULL, *p;
    Erro e;
    int i;

    assert(sensorContar(l) == 0);
    assert(sensorPesquisar(l, 1) == NULL);                 /* lista vazia */

    l = sensorInserir(l, 30, "C", 30.0f, &e); assert(e == OK);
    l = sensorInserir(l, 10, "A", 30.0f, &e); assert(e == OK);
    l = sensorInserir(l, 20, "B", 30.0f, &e); assert(e == OK);
    assert(l->id == 10 && l->prox->id == 20 && l->prox->prox->id == 30);   /* ordenada */
    assert(sensorContar(l) == 3);

    l = sensorInserir(l, 20, "X", 5.0f, &e);               /* id repetido */
    assert(e == ERRO_DUPLICADO && sensorContar(l) == 3);

    assert(l->linha != l->prox->linha && l->prox->linha != l->prox->prox->linha);   /* linhas distintas */

    l = sensorRemover(l, 10, &e);                          /* o primeiro */
    assert(e == OK && l->id == 20);
    l = sensorRemover(l, 30, &e);                          /* o ultimo */
    assert(e == OK && l->prox == NULL);
    l = sensorRemover(l, 99, &e);                          /* inexistente */
    assert(e == ERRO_INEXISTENTE && sensorContar(l) == 1);
    l = sensorRemover(l, 20, &e);                          /* unico no */
    assert(e == OK && l == NULL);

    for (i = 1; i <= MAX_SENSORES; i++) {                  /* encher */
        l = sensorInserir(l, i, "S", 30.0f, &e);
        assert(e == OK);
    }
    l = sensorInserir(l, 100, "S", 30.0f, &e);
    assert(e == ERRO_CHEIO && sensorContar(l) == MAX_SENSORES);
    p = sensorPesquisar(l, 5);
    assert(p != NULL);
    i = p->linha;
    l = sensorRemover(l, 5, &e);
    l = sensorInserir(l, 100, "S", 30.0f, &e);             /* reutiliza a linha livre */
    assert(e == OK && sensorPesquisar(l, 100)->linha == i);

    l = sensorLibertar(l);
    assert(l == NULL);
}

/* ---------- fila circular ---------- */
static void testeFila(void) {
    Fila f;
    Leitura l, out;
    int i;

    filaIniciar(&f);
    assert(filaVazia(&f) && !filaCheia(&f));
    assert(!desenfileirar(&f, &out));                      /* underflow */

    for (i = 0; i < FILA_MAX; i++) {
        l.id = i; l.hora = 0; l.valor = (float) i;
        assert(enfileirar(&f, l));
    }
    assert(filaCheia(&f));
    assert(!enfileirar(&f, l));                            /* overflow */
    for (i = 0; i < FILA_MAX; i++) {
        assert(desenfileirar(&f, &out));
        assert(out.id == i);                               /* FIFO */
    }
    assert(filaVazia(&f));

    for (i = 0; i < FILA_MAX * 3 + 5; i++) {               /* os indices dao a volta */
        l.id = i; l.hora = 1; l.valor = 1.0f;
        assert(enfileirar(&f, l));
        assert(f.ini < FILA_MAX && f.fim < FILA_MAX);
        assert(desenfileirar(&f, &out) && out.id == i);
    }
    assert(filaVazia(&f));
}

/* ---------- pilha de alarmes ---------- */
static void testePilha(void) {
    Pilha p;
    Alarme a, out;
    int i;

    pilhaIniciar(&p);
    assert(pilhaVazia(&p) && pilhaTamanho(&p) == 0);
    assert(!pop(&p, &out) && !peek(&p, &out));             /* underflow */

    a.id = 1; a.hora = 3; a.valor = 40.0f; a.limite = 30.0f;
    assert(push(&p, a));
    a.id = 2; a.hora = 4;
    assert(push(&p, a));
    assert(peek(&p, &out) && out.id == 2 && pilhaTamanho(&p) == 2);   /* peek nao retira */
    assert(pop(&p, &out) && out.id == 2);                  /* LIFO */
    assert(pop(&p, &out) && out.id == 1);
    assert(!pop(&p, &out));

    for (i = 0; i < PILHA_MAX; i++)
        assert(push(&p, a));
    assert(pilhaCheia(&p) && !push(&p, a));                /* overflow */
}

/* ---------- matriz e estatisticas ---------- */
static void testeMatriz(void) {
    Matriz m;
    float x;
    float v[4] = {5.0f, 99.0f, -3.0f, 7.0f};
    int tem[4] = {1, 0, 1, 1};
    float neg[3] = {-5.0f, -2.0f, -9.0f};
    int todos[3] = {1, 1, 1};

    matrizIniciar(&m);
    assert(matrizContar(&m, 0) == 0);
    assert(!estMedia(&m, 0, &x) && !estMinimo(&m, 0, &x) && !estMaximo(&m, 0, &x));   /* sem leituras */

    assert(matrizRegistar(&m, 0, 0, 20.0f));
    assert(matrizRegistar(&m, 0, 1, 30.0f));
    assert(matrizRegistar(&m, 0, 2, 10.0f));
    assert(matrizRegistar(&m, 0, 23, 40.0f));
    assert(matrizContar(&m, 0) == 4);
    assert(estMedia(&m, 0, &x) && iguais(x, 25.0f));
    assert(estMinimo(&m, 0, &x) && iguais(x, 10.0f));
    assert(estMaximo(&m, 0, &x) && iguais(x, 40.0f));

    assert(matrizRegistar(&m, 0, 23, 15.0f));              /* substitui a leitura da mesma hora */
    assert(matrizContar(&m, 0) == 4);
    assert(estMaximo(&m, 0, &x) && iguais(x, 30.0f));

    assert(!matrizRegistar(&m, 0, 24, 1.0f));              /* hora invalida */
    assert(!matrizRegistar(&m, MAX_SENSORES, 0, 1.0f));    /* linha invalida */

    matrizLimparLinha(&m, 0);
    assert(matrizContar(&m, 0) == 0);

    assert(iguais(maxRecursivo(v, tem, 4), 7.0f));         /* ignora o 99 sem leitura */
    assert(iguais(maxRecursivo(neg, todos, 3), -2.0f));    /* negativos */
    assert(maxRecursivo(v, tem, 0) == SEM_VALOR);          /* caso base */
}

/* ---------- pesquisa binaria ---------- */
static void testePesquisa(void) {
    int v[9] = {3, 8, 12, 17, 21, 25, 30, 36, 41};
    int um[1] = {7};

    assert(pesquisaBinaria(v, 9, 30) == 6);                /* rastreio da Aula 6 */
    assert(pesquisaBinaria(v, 9, 10) == -1);
    assert(pesquisaBinaria(v, 9, 3) == 0);
    assert(pesquisaBinaria(v, 9, 41) == 8);
    assert(pesquisaBinaria(v, 9, 100) == -1);
    assert(pesquisaBinaria(v, 0, 3) == -1);                /* vazio */
    assert(pesquisaBinaria(um, 1, 7) == 0);
    assert(pesquisaBinaria(um, 1, 8) == -1);
}

/* ---------- ordenacao ---------- */
static ItemSensor item(int id, int n, float media) {
    ItemSensor it;
    memset(&it, 0, sizeof(it));
    it.id = id; it.n = n; it.media = media;
    return it;
}

static void testeOrdenacao(void) {
    ItemSensor v[5];
    ItemSensor um[1];

    v[0] = item(1, 24, 20.0f); v[1] = item(2, 24, 30.0f); v[2] = item(3, 24, 10.0f);
    v[3] = item(4, 24, 25.0f); v[4] = item(5, 24, 15.0f);
    ordenarPorMedia(v, 5);                                  /* desordenado */
    assert(estaOrdenadoPorMedia(v, 5));
    assert(v[0].id == 2 && v[1].id == 4 && v[2].id == 1 && v[3].id == 5 && v[4].id == 3);

    ordenarPorMedia(v, 5);                                  /* ja ordenado */
    assert(v[0].id == 2 && v[4].id == 3);

    v[0] = item(1, 24, 10.0f); v[1] = item(2, 24, 15.0f); v[2] = item(3, 24, 20.0f);
    v[3] = item(4, 24, 25.0f); v[4] = item(5, 24, 30.0f);
    ordenarPorMedia(v, 5);                                  /* ordem inversa */
    assert(v[0].id == 5 && v[4].id == 1);

    v[0] = item(1, 24, 20.0f); v[1] = item(2, 24, 20.0f); v[2] = item(3, 24, 20.0f);
    v[3] = item(4, 24, 25.0f); v[4] = item(5, 24, 20.0f);
    ordenarPorMedia(v, 5);                                  /* repetidos: estavel */
    assert(v[0].id == 4 && v[1].id == 1 && v[2].id == 2 && v[3].id == 3 && v[4].id == 5);

    v[0] = item(1, 0, 0.0f); v[1] = item(2, 24, -5.0f); v[2] = item(3, 0, 0.0f);
    v[3] = item(4, 24, -20.0f); v[4] = item(5, 24, 0.0f);
    ordenarPorMedia(v, 5);                                  /* negativos e sem leituras */
    assert(v[0].id == 5 && v[1].id == 2 && v[2].id == 4 && v[3].id == 1 && v[4].id == 3);

    ordenarPorMedia(v, 0);                                  /* 0 e 1 elementos */
    um[0] = item(9, 1, 1.0f);
    ordenarPorMedia(um, 1);
    assert(um[0].id == 9 && estaOrdenadoPorMedia(um, 1));
}

/* ---------- ficheiros ---------- */
static void escrever(const char *nome, const char *texto) {
    FILE *f = fopen(nome, "w");
    assert(f != NULL);
    fputs(texto, f);
    fclose(f);
}

static void testeFicheiros(void) {
    Sensor *l = NULL, *b = NULL;
    int lidos, invalidos;
    FILE *f;
    Leitura r;
    int inval = 0;
    Alarme a;
    ItemSensor it[2];
    char linha[256];

    /* ficheiro inexistente */
    assert(carregarSensores("nao_existe.csv", &l, &lidos, &invalidos) == ERRO_FICHEIRO);
    assert(l == NULL && lidos == 0);

    /* cabecalho, linhas em branco, nome com espaco, \r\n, linhas invalidas e id repetido */
    escrever(T_SENSORES,
             "id;nome;limite\n"
             "\n"
             "2;Sala B;28.5\r\n"
             "1;Lab A;30\n"
             "abc\n"
             "3;Sem limite\n"
             "4;Limite mau;xyz\n"
             "5;Campos a mais;30;extra\n"
             "0;Id zero;30\n"
             "6;Limite absurdo;900\n"
             "1;Repetido;20\n");
    assert(carregarSensores(T_SENSORES, &l, &lidos, &invalidos) == OK);
    assert(lidos == 2 && invalidos == 7);
    assert(l->id == 1 && strcmp(l->nome, "Lab A") == 0 && iguais(l->limite, 30.0f));
    assert(l->prox->id == 2 && strcmp(l->prox->nome, "Sala B") == 0 && iguais(l->prox->limite, 28.5f));

    /* ida e volta: guardar e carregar */
    assert(guardarSensores(T_SENSORES, l) == OK);
    assert(carregarSensores(T_SENSORES, &b, &lidos, &invalidos) == OK);
    assert(lidos == 2 && invalidos == 0 && sensorContar(b) == 2);
    assert(strcmp(b->nome, "Lab A") == 0 && b->prox->id == 2);
    assert(guardarSensores("pasta_inexistente/x.csv", l) == ERRO_FICHEIRO);
    l = sensorLibertar(l);
    b = sensorLibertar(b);

    /* leituras: validas e invalidas */
    escrever(T_LEITURAS,
             "id;hora;valor\n"
             "1;0;20.5\n"
             "1;24;20.5\n"
             "1;-1;20.5\n"
             "1;5;999\n"
             "x;y;z\n"
             "1;5\n"
             "\n"
             "2;23;-10.0\n");
    f = fopen(T_LEITURAS, "r");
    assert(f != NULL);
    assert(lerProximaLeitura(f, &r, &inval) && r.id == 1 && r.hora == 0 && iguais(r.valor, 20.5f));
    assert(lerProximaLeitura(f, &r, &inval) && r.id == 2 && r.hora == 23 && iguais(r.valor, -10.0f));
    assert(!lerProximaLeitura(f, &r, &inval));
    assert(inval == 5);
    fclose(f);

    /* log de alarmes (modo "a") */
    remove(T_LOG);
    a.id = 1; a.hora = 7; a.valor = 35.5f; a.limite = 30.0f;
    assert(registarAlarmeLog(T_LOG, &a, "Lab A") == OK);
    assert(registarAlarmeLog(T_LOG, &a, "Lab A") == OK);
    assert(contarLinhas(T_LOG) == 2);
    assert(registarAlarmeLog("pasta_inexistente/x.log", &a, "x") == ERRO_FICHEIRO);

    /* relatorio */
    it[0] = item(1, 24, 20.0f); strcpy(it[0].nome, "Lab A"); it[0].limite = 30; it[0].minimo = 10; it[0].maximo = 35;
    it[1] = item(2, 0, 0.0f);   strcpy(it[1].nome, "Sala B"); it[1].limite = 25;
    assert(escreverRelatorio(T_RELAT, it, 2, 24, 3, 1) == OK);
    f = fopen(T_RELAT, "r");
    assert(f != NULL);
    assert(fgets(linha, sizeof(linha), f) != NULL && strstr(linha, "RELATORIO") != NULL);
    fclose(f);
    assert(escreverRelatorio("pasta_inexistente/x.txt", it, 2, 24, 3, 1) == ERRO_FICHEIRO);

    remove(T_SENSORES); remove(T_LEITURAS); remove(T_LOG); remove(T_RELAT);
}

/* ---------- monitor: fila + matriz + pilha + log, de ponta a ponta ---------- */
static void testeMonitor(void) {
    Monitor m;
    FILE *f;
    int h, lidos, invalidos;
    ItemSensor v[MAX_SENSORES];
    Alarme a;
    Sensor *s;
    float x;

    remove(T_LOG);
    monitorIniciar(&m, T_LOG);
    assert(monitorInserirSensor(&m, 1, "A", 30.0f) == OK);
    assert(monitorInserirSensor(&m, 2, "B", 25.0f) == OK);
    assert(monitorInserirSensor(&m, 2, "B", 25.0f) == ERRO_DUPLICADO);

    /* 2 sensores x 24 horas = 48 leituras > FILA_MAX: a fila enche e e processada varias vezes */
    f = fopen(T_LEITURAS, "w");
    assert(f != NULL);
    fprintf(f, "id;hora;valor\n");
    for (h = 0; h < HORAS; h++) {
        fprintf(f, "1;%d;%.1f\n", h, 20.0 + h * 0.5);       /* acima de 30 nas horas 21, 22, 23 */
        fprintf(f, "2;%d;%.1f\n", h, (h == 5) ? 40.0 : 10.0); /* acima de 25 na hora 5 */
    }
    fprintf(f, "9;0;10.0\n");                               /* sensor inexistente */
    fprintf(f, "1;30;10.0\n");                              /* hora invalida */
    fprintf(f, "abc\n");                                    /* formato invalido */
    fclose(f);

    assert(monitorProcessarLeituras(&m, "nao_existe.csv") == ERRO_FICHEIRO);
    assert(monitorProcessarLeituras(&m, T_LEITURAS) == OK);
    assert(m.leituras == 48);
    assert(m.rejeitadas == 3);
    assert(m.alarmesGerados == 4 && m.alarmesPerdidos == 0 && m.falhasLog == 0);
    assert(pilhaTamanho(&m.alarmes) == 4);
    assert(filaVazia(&m.fila));
    assert(contarLinhas(T_LOG) == 4);

    /* o alarme mais recente e o ultimo a chegar: sensor 1, hora 23 */
    assert(peek(&m.alarmes, &a) && a.id == 1 && a.hora == 23 && iguais(a.valor, 31.5f));
    assert(pop(&m.alarmes, &a) && a.id == 1 && a.hora == 23);
    assert(pop(&m.alarmes, &a) && a.hora == 22);
    assert(pop(&m.alarmes, &a) && a.hora == 21);
    assert(pop(&m.alarmes, &a) && a.id == 2 && a.hora == 5 && iguais(a.valor, 40.0f));
    assert(!pop(&m.alarmes, &a));

    /* estatisticas */
    assert(monitorConstruirItens(&m, v) == 2);
    assert(v[0].id == 1 && v[0].n == 24 && iguais(v[0].media, 25.75f)
           && iguais(v[0].minimo, 20.0f) && iguais(v[0].maximo, 31.5f));
    assert(v[1].id == 2 && v[1].n == 24 && iguais(v[1].media, 11.25f)
           && iguais(v[1].minimo, 10.0f) && iguais(v[1].maximo, 40.0f));

    /* ordenar por media */
    ordenarPorMedia(v, 2);
    assert(v[0].id == 1 && v[1].id == 2);
    assert(escreverRelatorio(T_RELAT, v, 2, m.leituras, m.rejeitadas, m.alarmesGerados) == OK);

    /* pesquisa binaria */
    s = monitorPesquisarSensor(&m, 2);
    assert(s != NULL && strcmp(s->nome, "B") == 0);
    assert(monitorPesquisarSensor(&m, 7) == NULL);

    /* remover um sensor apaga a sua linha da matriz e reutiliza-a */
    assert(monitorRemoverSensor(&m, 1) == OK);
    assert(monitorRemoverSensor(&m, 1) == ERRO_INEXISTENTE);
    assert(monitorConstruirItens(&m, v) == 1 && v[0].id == 2);
    assert(monitorInserirSensor(&m, 3, "C", 30.0f) == OK);
    assert(monitorConstruirItens(&m, v) == 2 && v[1].id == 3 && v[1].n == 0);   /* linha limpa */
    assert(!estMedia(&m.matriz, sensorPesquisar(m.sensores, 3)->linha, &x));

    /* carregar sensores atraves do monitor */
    monitorLibertar(&m);
    assert(m.sensores == NULL);
    escrever(T_SENSORES, "1;A;30\n2;B;25\n");
    assert(monitorCarregarSensores(&m, T_SENSORES, &lidos, &invalidos) == OK && lidos == 2);
    monitorLibertar(&m);

    /* leituras sem sensores carregados: todas rejeitadas */
    monitorIniciar(&m, NULL);
    assert(monitorProcessarLeituras(&m, T_LEITURAS) == OK);
    assert(m.leituras == 0 && m.rejeitadas == 3 + 48 + 0 && m.alarmesGerados == 0);

    /* falha ao gravar o log: o alarme conta como falha mas o programa continua */
    monitorIniciar(&m, "pasta_inexistente/alarmes.log");
    monitorInserirSensor(&m, 1, "A", 30.0f);
    assert(monitorProcessarLeituras(&m, T_LEITURAS) == OK);
    assert(m.alarmesGerados == 3 && m.falhasLog == 3 && pilhaTamanho(&m.alarmes) == 3);
    monitorLibertar(&m);

    remove(T_SENSORES); remove(T_LEITURAS); remove(T_LOG); remove(T_RELAT);
}

int main(void) {
    testeLista();
    testeFila();
    testePilha();
    testeMatriz();
    testePesquisa();
    testeOrdenacao();
    testeFicheiros();
    testeMonitor();
    printf("Todos os testes passaram\n");
    return 0;
}
