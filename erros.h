/* erros.h - codigos de erro comuns (Aula 9: enum em vez de numeros magicos) */
#ifndef ERROS_H
#define ERROS_H

typedef enum {
    OK,
    ERRO_FICHEIRO,
    ERRO_MEMORIA,
    ERRO_FORMATO,
    ERRO_DUPLICADO,
    ERRO_CHEIO,
    ERRO_INEXISTENTE
} Erro;

/* Texto para mostrar ao utilizador. */
const char *erroTexto(Erro e);

#endif
