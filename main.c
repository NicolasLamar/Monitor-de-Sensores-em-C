/* main.c - Monitor de Sensores | Programacao II | UNISOM
 * Menu e fluxo do programa; a logica esta nos modulos. */
#include <stdio.h>
#include "monitor.h"
#include "ficheiros.h"
#include "ordenacao.h"
#include "entrada.h"

#define FICH_SENSORES  "sensores.csv"
#define FICH_LEITURAS  "leituras.csv"
#define FICH_RELATORIO "relatorio.txt"
#define FICH_LOG       "alarmes.log"

static void mostrarMenu(void) {
    printf("\n=== MONITOR DE SENSORES ===\n");
    printf(" 1. Carregar sensores\n");
    printf(" 2. Inserir sensor\n");
    printf(" 3. Remover sensor\n");
    printf(" 4. Listar sensores\n");
    printf(" 5. Guardar sensores\n");
    printf(" 6. Carregar e processar leituras\n");
    printf(" 7. Estatisticas por sensor\n");
    printf(" 8. Ver alarme mais recente\n");
    printf(" 9. Retirar alarme mais recente\n");
    printf("10. Pesquisar sensor por id\n");
    printf("11. Listar sensores por media\n");
    printf("12. Gravar relatorio\n");
    printf(" 0. Sair\n");
}

static void listarSensores(const Monitor *m) {
    const Sensor *s;
    if (m->sensores == NULL) {
        printf("Nao ha sensores. Use a opcao 1 ou 2.\n");
        return;
    }
    printf("%-4s %-20s %7s\n", "Id", "Nome", "Limite");
    for (s = m->sensores; s != NULL; s = s->prox)
        printf("%-4d %-20s %7.1f\n", s->id, s->nome, s->limite);
    printf("Total: %d sensor(es)\n", sensorContar(m->sensores));
}

static void mostrarEstatisticas(const ItemSensor v[], int n) {
    int i;
    if (n == 0) {
        printf("Nao ha sensores.\n");
        return;
    }
    printf("%-4s %-20s %9s %7s %7s %7s\n", "Id", "Nome", "Leituras", "Media", "Minimo", "Maximo");
    for (i = 0; i < n; i++) {
        if (v[i].n == 0)
            printf("%-4d %-20s %9d %7s %7s %7s\n", v[i].id, v[i].nome, 0, "-", "-", "-");
        else
            printf("%-4d %-20s %9d %7.2f %7.1f %7.1f\n", v[i].id, v[i].nome, v[i].n,
                   v[i].media, v[i].minimo, v[i].maximo);
    }
}

static void mostrarAlarme(const Monitor *m, const Alarme *a) {
    const Sensor *s = sensorPesquisar(m->sensores, a->id);
    printf("ALARME: sensor %d (%s), hora %d: %.1f C > limite %.1f C\n",
           a->id, (s != NULL) ? s->nome : "removido", a->hora, a->valor, a->limite);
}

static void opCarregarSensores(Monitor *m, const char *ficheiro) {
    int lidos, invalidos;
    Erro e = monitorCarregarSensores(m, ficheiro, &lidos, &invalidos);
    if (e != OK) {
        printf("Erro ao carregar '%s': %s.\n", ficheiro, erroTexto(e));
        return;
    }
    printf("%d sensor(es) carregado(s) de '%s'.\n", lidos, ficheiro);
    if (invalidos > 0)
        printf("Aviso: %d linha(s) ignorada(s) (formato invalido, id repetido ou lista cheia).\n", invalidos);
}

static void opInserirSensor(Monitor *m) {
    int id;
    char nome[TAM_NOME];
    float limite;
    Erro e;
    if (!lerInteiro("Id (1 a 999999): ", 1, 999999, &id)) return;
    if (!lerTexto("Nome: ", nome, sizeof(nome))) return;
    if (!lerReal("Limite de alarme (graus C): ", TEMP_MIN, TEMP_MAX, &limite)) return;
    e = monitorInserirSensor(m, id, nome, limite);
    if (e == OK) printf("Sensor %d inserido.\n", id);
    else printf("Nao foi possivel inserir: %s.\n", erroTexto(e));
}

static void opRemoverSensor(Monitor *m) {
    int id;
    Erro e;
    if (!lerInteiro("Id do sensor a remover: ", 1, 999999, &id)) return;
    e = monitorRemoverSensor(m, id);
    if (e == OK) printf("Sensor %d removido.\n", id);
    else printf("Nao foi possivel remover: %s.\n", erroTexto(e));
}

static void opProcessarLeituras(Monitor *m, const char *ficheiro) {
    Erro e;
    if (m->sensores == NULL) {
        printf("Carregue ou insira sensores primeiro.\n");
        return;
    }
    e = monitorProcessarLeituras(m, ficheiro);
    if (e != OK) {
        printf("Erro ao abrir '%s': %s.\n", ficheiro, erroTexto(e));
        return;
    }
    printf("%d leitura(s) processada(s), %d rejeitada(s).\n", m->leituras, m->rejeitadas);
    printf("%d alarme(s) gerado(s); %d na pilha.\n", m->alarmesGerados, pilhaTamanho(&m->alarmes));
    if (m->alarmesPerdidos > 0)
        printf("Aviso: %d alarme(s) nao couberam na pilha.\n", m->alarmesPerdidos);
    if (m->falhasLog > 0)
        printf("Aviso: %d alarme(s) nao foram gravados em '%s'.\n", m->falhasLog, FICH_LOG);
}

static void opPesquisar(const Monitor *m) {
    int id;
    const Sensor *s;
    if (!lerInteiro("Id a pesquisar: ", 1, 999999, &id)) return;
    s = monitorPesquisarSensor(m, id);
    if (s == NULL) printf("Sensor %d nao existe.\n", id);
    else printf("Encontrado: %d | %s | limite %.1f C\n", s->id, s->nome, s->limite);
}

static void opListarPorMedia(const Monitor *m) {
    ItemSensor v[MAX_SENSORES];
    int n = monitorConstruirItens(m, v), i;
    if (n == 0) {
        printf("Nao ha sensores.\n");
        return;
    }
    ordenarPorMedia(v, n);
    printf("%-3s %-4s %-20s %7s\n", "Pos", "Id", "Nome", "Media");
    for (i = 0; i < n; i++) {
        if (v[i].n == 0)
            printf("%-3d %-4d %-20s %7s\n", i + 1, v[i].id, v[i].nome, "sem leituras");
        else
            printf("%-3d %-4d %-20s %7.2f\n", i + 1, v[i].id, v[i].nome, v[i].media);
    }
}

static void opGravarRelatorio(const Monitor *m) {
    ItemSensor v[MAX_SENSORES];
    int n = monitorConstruirItens(m, v);
    Erro e = escreverRelatorio(FICH_RELATORIO, v, n, m->leituras, m->rejeitadas, m->alarmesGerados);
    if (e == OK) printf("Relatorio gravado em '%s'.\n", FICH_RELATORIO);
    else printf("Erro ao gravar '%s': %s.\n", FICH_RELATORIO, erroTexto(e));
}

int main(int argc, char *argv[]) {
    const char *fSensores = (argc > 1) ? argv[1] : FICH_SENSORES;
    const char *fLeituras = (argc > 2) ? argv[2] : FICH_LEITURAS;
    Monitor m;
    ItemSensor v[MAX_SENSORES];
    Alarme a;
    Erro e;
    int op = -1, n;

    monitorIniciar(&m, FICH_LOG);

    while (op != 0) {
        mostrarMenu();
        if (!lerInteiro("Opcao: ", 0, 12, &op))
            break;                                /* fim da entrada */
        switch (op) {
            case 1:  opCarregarSensores(&m, fSensores); break;
            case 2:  opInserirSensor(&m); break;
            case 3:  opRemoverSensor(&m); break;
            case 4:  listarSensores(&m); break;
            case 5:
                e = guardarSensores(fSensores, m.sensores);
                if (e == OK) printf("Sensores guardados em '%s'.\n", fSensores);
                else printf("Erro ao guardar '%s': %s.\n", fSensores, erroTexto(e));
                break;
            case 6:  opProcessarLeituras(&m, fLeituras); break;
            case 7:
                n = monitorConstruirItens(&m, v);
                mostrarEstatisticas(v, n);
                break;
            case 8:
                if (peek(&m.alarmes, &a)) mostrarAlarme(&m, &a);
                else printf("Nao ha alarmes na pilha.\n");
                break;
            case 9:
                if (pop(&m.alarmes, &a)) {
                    printf("Retirado: ");
                    mostrarAlarme(&m, &a);
                    printf("Restam %d alarme(s) na pilha.\n", pilhaTamanho(&m.alarmes));
                } else {
                    printf("Nao ha alarmes na pilha.\n");
                }
                break;
            case 10: opPesquisar(&m); break;
            case 11: opListarPorMedia(&m); break;
            case 12: opGravarRelatorio(&m); break;
            case 0:  printf("Adeus.\n"); break;
        }
    }

    monitorLibertar(&m);
    return 0;
}
