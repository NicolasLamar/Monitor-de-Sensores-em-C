#include "ordenacao.h"

/* a deve vir antes de b? (media maior; sem leituras vai para o fim) */
static int antes(const ItemSensor *a, const ItemSensor *b) {
    if (a->n == 0) return 0;
    if (b->n == 0) return 1;
    return a->media > b->media;
}

void ordenarPorMedia(ItemSensor v[], int n) {
    int i, j;
    ItemSensor chave;
    for (i = 1; i < n; i++) {
        chave = v[i];                     /* a inserir na parte ordenada */
        j = i - 1;
        while (j >= 0 && antes(&chave, &v[j])) {
            v[j + 1] = v[j];              /* desloca */
            j--;
        }
        v[j + 1] = chave;
    }
}

int estaOrdenadoPorMedia(const ItemSensor v[], int n) {
    int i;
    for (i = 1; i < n; i++)
        if (antes(&v[i], &v[i - 1]))
            return 0;
    return 1;
}
