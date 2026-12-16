#include <string.h>
#include "estatisticas.h"

void matrizIniciar(Matriz *m) { memset(m, 0, sizeof(*m)); }

void matrizLimparLinha(Matriz *m, int linha) {
    int h;
    if (linha < 0 || linha >= MAX_SENSORES) return;
    for (h = 0; h < HORAS; h++) {
        m->valor[linha][h] = 0;
        m->tem[linha][h] = 0;
    }
}

int matrizRegistar(Matriz *m, int linha, int hora, float valor) {
    if (linha < 0 || linha >= MAX_SENSORES || hora < 0 || hora >= HORAS)
        return 0;
    m->valor[linha][hora] = valor;
    m->tem[linha][hora] = 1;
    return 1;
}

int matrizContar(const Matriz *m, int linha) {
    int h, n = 0;
    if (linha < 0 || linha >= MAX_SENSORES) return 0;
    for (h = 0; h < HORAS; h++)
        if (m->tem[linha][h]) n++;
    return n;
}

int estMedia(const Matriz *m, int linha, float *media) {
    int h, n = 0;
    float soma = 0;
    if (linha < 0 || linha >= MAX_SENSORES) return 0;
    for (h = 0; h < HORAS; h++)
        if (m->tem[linha][h]) {
            soma += m->valor[linha][h];
            n++;
        }
    if (n == 0) return 0;
    *media = soma / n;
    return 1;
}

int estMinimo(const Matriz *m, int linha, float *minimo) {
    int h, achou = 0;
    float min = 0;
    if (linha < 0 || linha >= MAX_SENSORES) return 0;
    for (h = 0; h < HORAS; h++)
        if (m->tem[linha][h] && (!achou || m->valor[linha][h] < min)) {
            min = m->valor[linha][h];
            achou = 1;
        }
    if (!achou) return 0;
    *minimo = min;
    return 1;
}

float maxRecursivo(const float v[], const int tem[], int n) {
    float m;
    if (n == 0) return SEM_VALOR;         /* caso base: nada para comparar */
    m = maxRecursivo(v, tem, n - 1);      /* maior dos n-1 anteriores */
    if (tem[n - 1] && v[n - 1] > m)
        return v[n - 1];
    return m;
}

int estMaximo(const Matriz *m, int linha, float *maximo) {
    if (linha < 0 || linha >= MAX_SENSORES || matrizContar(m, linha) == 0)
        return 0;
    *maximo = maxRecursivo(m->valor[linha], m->tem[linha], HORAS);
    return 1;
}
