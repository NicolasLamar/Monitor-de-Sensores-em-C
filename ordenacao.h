/* ordenacao.h - ordenacao por insercao (Aula 6/7) */
#ifndef ORDENACAO_H
#define ORDENACAO_H

#include "estatisticas.h"

/**
 * Ordena os sensores pela media, da maior para a menor (ordenacao por insercao, estavel).
 * Os sensores sem leituras (n == 0) ficam no fim.
 */
void ordenarPorMedia(ItemSensor v[], int n);

/** @return 1 se v esta ordenado pela media (maior primeiro), 0 caso contrario */
int estaOrdenadoPorMedia(const ItemSensor v[], int n);

#endif
