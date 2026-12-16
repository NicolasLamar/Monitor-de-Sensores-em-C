#include <stdlib.h>
#include <string.h>
#include "sensor.h"

Sensor *sensorPesquisar(Sensor *ini, int id) {
    Sensor *p = ini;
    while (p != NULL && p->id != id)      /* p != NULL primeiro (curto-circuito) */
        p = p->prox;
    return p;
}

/* Primeira linha da matriz que nenhum sensor esta a usar; -1 se todas ocupadas. */
static int linhaLivre(const Sensor *ini) {
    int usada[MAX_SENSORES] = {0};
    int l;
    const Sensor *p;
    for (p = ini; p != NULL; p = p->prox)
        usada[p->linha] = 1;
    for (l = 0; l < MAX_SENSORES; l++)
        if (!usada[l])
            return l;
    return -1;
}

Sensor *sensorInserir(Sensor *ini, int id, const char *nome, float limite, Erro *erro) {
    Sensor *n, *p, *ant = NULL;
    int linha;

    if (sensorPesquisar(ini, id) != NULL) {
        *erro = ERRO_DUPLICADO;
        return ini;
    }
    linha = linhaLivre(ini);
    if (linha < 0) {
        *erro = ERRO_CHEIO;
        return ini;
    }
    n = malloc(sizeof(Sensor));
    if (n == NULL) {
        *erro = ERRO_MEMORIA;
        return ini;
    }
    n->id = id;
    strncpy(n->nome, nome, TAM_NOME - 1);
    n->nome[TAM_NOME - 1] = '\0';
    n->limite = limite;
    n->linha = linha;

    p = ini;                              /* procura o lugar: lista ordenada por id */
    while (p != NULL && p->id < id) {
        ant = p;
        p = p->prox;
    }
    n->prox = p;
    if (ant == NULL) ini = n;             /* novo primeiro */
    else ant->prox = n;
    *erro = OK;
    return ini;
}

Sensor *sensorRemover(Sensor *ini, int id, Erro *erro) {
    Sensor *p = ini, *ant = NULL;
    while (p != NULL && p->id != id) {
        ant = p;
        p = p->prox;
    }
    if (p == NULL) {
        *erro = ERRO_INEXISTENTE;
        return ini;
    }
    if (ant == NULL) ini = p->prox;       /* era o primeiro */
    else ant->prox = p->prox;
    free(p);
    *erro = OK;
    return ini;
}

int sensorContar(const Sensor *ini) {
    int n = 0;
    for (; ini != NULL; ini = ini->prox)
        n++;
    return n;
}

Sensor *sensorLibertar(Sensor *ini) {
    Sensor *p;
    while (ini != NULL) {
        p = ini;
        ini = ini->prox;                  /* guardar o seguinte antes do free */
        free(p);
    }
    return NULL;
}
