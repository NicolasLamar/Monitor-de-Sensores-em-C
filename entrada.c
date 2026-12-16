#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "entrada.h"

/* Le uma linha inteira (sem o '\n'); o que exceder tam e descartado. @return 1 se leu, 0 em EOF */
static int lerLinha(const char *msg, char *buf, size_t tam) {
    int c;
    char *nl;
    printf("%s", msg);
    if (fgets(buf, (int) tam, stdin) == NULL)
        return 0;
    nl = strchr(buf, '\n');
    if (nl != NULL) {
        *nl = '\0';
    } else {
        while ((c = getchar()) != '\n' && c != EOF)
            ;                                     /* limpa o resto da linha */
    }
    nl = strchr(buf, '\r');
    if (nl != NULL) *nl = '\0';
    return 1;
}

int lerInteiro(const char *msg, int min, int max, int *valor) {
    char buf[64], *fim;
    long v;
    for (;;) {
        if (!lerLinha(msg, buf, sizeof(buf))) return 0;
        v = strtol(buf, &fim, 10);
        if (fim != buf && *fim == '\0' && v >= min && v <= max) {
            *valor = (int) v;
            return 1;
        }
        printf("Valor invalido: escreva um inteiro entre %d e %d.\n", min, max);
    }
}

int lerReal(const char *msg, double min, double max, float *valor) {
    char buf[64], *fim;
    double v;
    for (;;) {
        if (!lerLinha(msg, buf, sizeof(buf))) return 0;
        v = strtod(buf, &fim);
        if (fim != buf && *fim == '\0' && v >= min && v <= max) {
            *valor = (float) v;
            return 1;
        }
        printf("Valor invalido: escreva um numero entre %.1f e %.1f.\n", min, max);
    }
}

int lerTexto(const char *msg, char *dest, size_t tam) {
    char buf[128];
    for (;;) {
        if (!lerLinha(msg, buf, sizeof(buf))) return 0;
        if (buf[0] != '\0' && strlen(buf) < tam && strchr(buf, ';') == NULL) {
            strcpy(dest, buf);
            return 1;
        }
        printf("Texto invalido: nao vazio, ate %d caracteres e sem ';'.\n", (int) tam - 1);
    }
}
