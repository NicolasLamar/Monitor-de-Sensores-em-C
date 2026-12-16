/* sensor.h - lista ligada de sensores (Aula 3), ordenada por id */
#ifndef SENSOR_H
#define SENSOR_H

#include "config.h"
#include "erros.h"

typedef struct Sensor {
    int id;
    char nome[TAM_NOME];
    float limite;          /* acima deste valor ha alarme */
    int linha;             /* linha deste sensor na matriz sensor x hora */
    struct Sensor *prox;
} Sensor;

/**
 * Procura um sensor pelo id (pesquisa linear).
 * @return o no encontrado, ou NULL se nao existir
 */
Sensor *sensorPesquisar(Sensor *ini, int id);

/**
 * Insere um sensor mantendo a lista ordenada por id e atribui-lhe uma linha livre da matriz.
 * @param erro recebe OK, ERRO_DUPLICADO, ERRO_CHEIO ou ERRO_MEMORIA
 * @return o (novo) inicio da lista; se falhar, a lista fica como estava
 */
Sensor *sensorInserir(Sensor *ini, int id, const char *nome, float limite, Erro *erro);

/**
 * Remove o sensor com o id dado.
 * @param erro recebe OK ou ERRO_INEXISTENTE
 * @return o (novo) inicio da lista
 */
Sensor *sensorRemover(Sensor *ini, int id, Erro *erro);

/* Numero de sensores na lista. */
int sensorContar(const Sensor *ini);

/* Liberta todos os nos e devolve NULL. */
Sensor *sensorLibertar(Sensor *ini);

#endif
