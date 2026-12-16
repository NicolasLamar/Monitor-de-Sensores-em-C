/* fila.h - fila circular de leituras (Aula 4); simula o buffer que recebe dados do microcontrolador */
#ifndef FILA_H
#define FILA_H

#define FILA_MAX 32

typedef struct {
    int id;
    int hora;
    float valor;
} Leitura;

typedef struct {
    Leitura dados[FILA_MAX];
    int ini;     /* posicao do primeiro */
    int fim;     /* proxima posicao livre */
    int n;       /* numero de elementos */
} Fila;

void filaIniciar(Fila *f);
int  filaVazia(const Fila *f);
int  filaCheia(const Fila *f);

/** @return 1 se correu bem, 0 se a fila esta cheia */
int enfileirar(Fila *f, Leitura l);

/** @return 1 se correu bem (valor em *l), 0 se a fila esta vazia */
int desenfileirar(Fila *f, Leitura *l);

#endif
