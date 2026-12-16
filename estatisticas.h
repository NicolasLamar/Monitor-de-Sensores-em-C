/* estatisticas.h - matriz sensor x hora e estatisticas (Aulas 2 e 5) */
#ifndef ESTATISTICAS_H
#define ESTATISTICAS_H

#include "config.h"

#define SEM_VALOR (-1.0e30f)

typedef struct {
    float valor[MAX_SENSORES][HORAS];
    int tem[MAX_SENSORES][HORAS];         /* 1 se ha leitura nessa hora */
} Matriz;

/* Estatisticas de um sensor, prontas a mostrar ou ordenar. */
typedef struct {
    int id;
    char nome[TAM_NOME];
    float limite;
    int n;                                /* numero de horas com leitura */
    float media, minimo, maximo;          /* so valem se n > 0 */
} ItemSensor;

void matrizIniciar(Matriz *m);
void matrizLimparLinha(Matriz *m, int linha);

/**
 * Guarda a leitura na posicao [linha][hora]; uma leitura posterior da mesma hora substitui a anterior.
 * @return 1 se correu bem, 0 se linha ou hora forem invalidas
 */
int matrizRegistar(Matriz *m, int linha, int hora, float valor);

/* Numero de horas com leitura numa linha. */
int matrizContar(const Matriz *m, int linha);

/** Media das leituras da linha. @return 1 se ha leituras (valor em *media), 0 caso contrario */
int estMedia(const Matriz *m, int linha, float *media);

/** Minimo das leituras da linha. @return 1 se ha leituras, 0 caso contrario */
int estMinimo(const Matriz *m, int linha, float *minimo);

/**
 * Maximo recursivo dos primeiros n elementos que tenham leitura (tem[i] == 1).
 * Caso base: n == 0 devolve SEM_VALOR.
 */
float maxRecursivo(const float v[], const int tem[], int n);

/** Maximo das leituras da linha, calculado com maxRecursivo. @return 1 se ha leituras, 0 caso contrario */
int estMaximo(const Matriz *m, int linha, float *maximo);

#endif
