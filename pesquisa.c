#include "pesquisa.h"

int pesquisaBinaria(const int v[], int n, int x) {
    int ini = 0, fim = n - 1, meio;
    while (ini <= fim) {
        meio = (ini + fim) / 2;
        if (v[meio] == x)
            return meio;
        if (v[meio] < x)
            ini = meio + 1;               /* procurar a direita */
        else
            fim = meio - 1;               /* procurar a esquerda */
    }
    return -1;
}
