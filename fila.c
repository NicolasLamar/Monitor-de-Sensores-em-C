#include "fila.h"

void filaIniciar(Fila *f) { f->ini = f->fim = f->n = 0; }
int  filaVazia(const Fila *f) { return f->n == 0; }
int  filaCheia(const Fila *f) { return f->n == FILA_MAX; }

int enfileirar(Fila *f, Leitura l) {
    if (filaCheia(f)) return 0;
    f->dados[f->fim] = l;
    f->fim = (f->fim + 1) % FILA_MAX;     /* volta ao 0 */
    f->n++;
    return 1;
}

int desenfileirar(Fila *f, Leitura *l) {
    if (filaVazia(f)) return 0;
    *l = f->dados[f->ini];
    f->ini = (f->ini + 1) % FILA_MAX;
    f->n--;
    return 1;
}
