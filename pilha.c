#include "pilha.h"

void pilhaIniciar(Pilha *p) { p->topo = -1; }
int  pilhaVazia(const Pilha *p) { return p->topo == -1; }
int  pilhaCheia(const Pilha *p) { return p->topo == PILHA_MAX - 1; }
int  pilhaTamanho(const Pilha *p) { return p->topo + 1; }

int push(Pilha *p, Alarme a) {
    if (pilhaCheia(p)) return 0;          /* overflow */
    p->topo++;                            /* primeiro sobe o topo... */
    p->dados[p->topo] = a;                /* ...depois guarda */
    return 1;
}

int pop(Pilha *p, Alarme *a) {
    if (pilhaVazia(p)) return 0;          /* underflow */
    *a = p->dados[p->topo];               /* primeiro le... */
    p->topo--;                            /* ...depois desce o topo */
    return 1;
}

int peek(const Pilha *p, Alarme *a) {
    if (pilhaVazia(p)) return 0;
    *a = p->dados[p->topo];
    return 1;
}
