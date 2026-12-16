#include "erros.h"

const char *erroTexto(Erro e) {
    switch (e) {
        case OK:               return "sem erro";
        case ERRO_FICHEIRO:    return "nao foi possivel abrir/escrever o ficheiro";
        case ERRO_MEMORIA:     return "sem memoria";
        case ERRO_FORMATO:     return "formato invalido";
        case ERRO_DUPLICADO:   return "ja existe um sensor com esse id";
        case ERRO_CHEIO:       return "numero maximo de sensores atingido";
        case ERRO_INEXISTENTE: return "sensor inexistente";
    }
    return "erro desconhecido";
}
