/* pilha.h - pilha de alarmes (Aula 4): o alarme mais recente fica no topo */
#ifndef PILHA_H
#define PILHA_H

#define PILHA_MAX 500

typedef struct {
    int id;          /* sensor */
    int hora;
    float valor;     /* leitura que ultrapassou o limite */
    float limite;
} Alarme;

typedef struct {
    Alarme dados[PILHA_MAX];
    int topo;        /* indice do topo; -1 = vazia */
} Pilha;

void pilhaIniciar(Pilha *p);
int  pilhaVazia(const Pilha *p);
int  pilhaCheia(const Pilha *p);
int  pilhaTamanho(const Pilha *p);

/** @return 1 se correu bem, 0 se a pilha esta cheia (overflow) */
int push(Pilha *p, Alarme a);

/** @return 1 se correu bem (alarme em *a), 0 se a pilha esta vazia (underflow) */
int pop(Pilha *p, Alarme *a);

/** Consulta o topo sem retirar. @return 1 se correu bem, 0 se vazia */
int peek(const Pilha *p, Alarme *a);

#endif
