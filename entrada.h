/* entrada.h - leitura validada do teclado (Aula 9: validar entradas) */
#ifndef ENTRADA_H
#define ENTRADA_H

#include <stddef.h>

/** Repete ate receber um inteiro em [min, max]. @return 1 se leu, 0 se acabou a entrada (EOF) */
int lerInteiro(const char *msg, int min, int max, int *valor);

/** Repete ate receber um numero real em [min, max]. @return 1 se leu, 0 se acabou a entrada (EOF) */
int lerReal(const char *msg, double min, double max, float *valor);

/**
 * Repete ate receber um texto nao vazio, com menos de tam caracteres e sem ';' (separador do CSV).
 * @return 1 se leu, 0 se acabou a entrada (EOF)
 */
int lerTexto(const char *msg, char *dest, size_t tam);

#endif
