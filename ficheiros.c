#include <ctype.h>
#include <string.h>
#include "ficheiros.h"

#define TAM_LINHA 256

/* So espacos ate ao fim da linha? (garante que nao ha campos a mais) */
static int restoVazio(const char *s) {
    while (*s != '\0') {
        if (!isspace((unsigned char) *s)) return 0;
        s++;
    }
    return 1;
}

/* Linhas a ignorar sem contar como erro: em branco ou cabecalho. */
static int ignorarLinha(const char *linha) {
    while (isspace((unsigned char) *linha)) linha++;
    return *linha == '\0' || strncmp(linha, "id;", 3) == 0;
}

static int analisarSensor(const char *linha, int *id, char nome[], float *limite) {
    int fim = 0;
    if (sscanf(linha, "%d;%29[^;];%f%n", id, nome, limite, &fim) != 3)
        return 0;
    if (!restoVazio(linha + fim)) return 0;
    return *id > 0 && *limite >= TEMP_MIN && *limite <= TEMP_MAX;
}

static int analisarLeitura(const char *linha, Leitura *l) {
    int fim = 0;
    if (sscanf(linha, "%d;%d;%f%n", &l->id, &l->hora, &l->valor, &fim) != 3)
        return 0;
    if (!restoVazio(linha + fim)) return 0;
    return l->id > 0 && l->hora >= 0 && l->hora < HORAS
        && l->valor >= TEMP_MIN && l->valor <= TEMP_MAX;
}

Erro carregarSensores(const char *nome, Sensor **lista, int *lidos, int *invalidos) {
    FILE *f;
    char linha[TAM_LINHA], nomeS[TAM_NOME];
    int id;
    float limite;
    Erro e;

    *lidos = 0;
    *invalidos = 0;
    f = fopen(nome, "r");
    if (f == NULL) return ERRO_FICHEIRO;
    while (fgets(linha, sizeof(linha), f) != NULL) {
        if (ignorarLinha(linha)) continue;
        if (!analisarSensor(linha, &id, nomeS, &limite)) {
            (*invalidos)++;
            continue;
        }
        *lista = sensorInserir(*lista, id, nomeS, limite, &e);
        if (e == OK) {
            (*lidos)++;
        } else if (e == ERRO_MEMORIA) {
            fclose(f);
            return ERRO_MEMORIA;
        } else {
            (*invalidos)++;               /* id repetido ou lista cheia */
        }
    }
    fclose(f);
    return OK;
}

Erro guardarSensores(const char *nome, const Sensor *lista) {
    FILE *f = fopen(nome, "w");
    if (f == NULL) return ERRO_FICHEIRO;
    for (; lista != NULL; lista = lista->prox)
        fprintf(f, "%d;%s;%.1f\n", lista->id, lista->nome, lista->limite);
    fclose(f);
    return OK;
}

int lerProximaLeitura(FILE *f, Leitura *l, int *invalidas) {
    char linha[TAM_LINHA];
    while (fgets(linha, sizeof(linha), f) != NULL) {
        if (ignorarLinha(linha)) continue;
        if (analisarLeitura(linha, l)) return 1;
        (*invalidas)++;
    }
    return 0;                             /* fim do ficheiro */
}

Erro registarAlarmeLog(const char *nome, const Alarme *a, const char *nomeSensor) {
    FILE *f = fopen(nome, "a");
    if (f == NULL) return ERRO_FICHEIRO;
    fprintf(f, "%d;%s;%d;%.1f;%.1f\n", a->id, nomeSensor, a->hora, a->valor, a->limite);
    fclose(f);
    return OK;
}

Erro escreverRelatorio(const char *nome, const ItemSensor v[], int n,
                       int leituras, int rejeitadas, int alarmes) {
    FILE *f = fopen(nome, "w");
    int i;
    const char *estado;
    if (f == NULL) return ERRO_FICHEIRO;

    fprintf(f, "RELATORIO DO MONITOR DE SENSORES\n");
    fprintf(f, "================================\n");
    fprintf(f, "Sensores: %d\n", n);
    fprintf(f, "Leituras validas: %d\n", leituras);
    fprintf(f, "Leituras rejeitadas: %d\n", rejeitadas);
    fprintf(f, "Alarmes: %d\n\n", alarmes);

    fprintf(f, "%-4s %-20s %7s %9s %7s %7s %7s  %s\n",
            "Id", "Nome", "Limite", "Leituras", "Media", "Minimo", "Maximo", "Estado");
    for (i = 0; i < n; i++) {
        if (v[i].n == 0) {
            fprintf(f, "%-4d %-20s %7.1f %9d %7s %7s %7s  %s\n",
                    v[i].id, v[i].nome, v[i].limite, 0, "-", "-", "-", "sem leituras");
        } else {
            estado = (v[i].maximo > v[i].limite) ? "ALARME" : "OK";
            fprintf(f, "%-4d %-20s %7.1f %9d %7.2f %7.1f %7.1f  %s\n",
                    v[i].id, v[i].nome, v[i].limite, v[i].n,
                    v[i].media, v[i].minimo, v[i].maximo, estado);
        }
    }
    fclose(f);
    return OK;
}
