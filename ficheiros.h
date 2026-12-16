/* ficheiros.h - ler e escrever ficheiros de texto (Aula 8) */
#ifndef FICHEIROS_H
#define FICHEIROS_H

#include <stdio.h>
#include "erros.h"
#include "sensor.h"
#include "fila.h"
#include "pilha.h"
#include "estatisticas.h"

/**
 * Carrega sensores.csv (id;nome;limite) para a lista. Linhas em branco e o cabecalho "id;..." sao
 * ignorados; linhas invalidas ou com id repetido sao contadas em *invalidos e saltadas.
 * @param lidos     recebe o numero de sensores inseridos
 * @return OK, ERRO_FICHEIRO (nao abre) ou ERRO_MEMORIA
 */
Erro carregarSensores(const char *nome, Sensor **lista, int *lidos, int *invalidos);

/** Grava a lista em formato CSV (id;nome;limite). @return OK ou ERRO_FICHEIRO */
Erro guardarSensores(const char *nome, const Sensor *lista);

/**
 * Le a proxima leitura valida (id;hora;valor) de um ficheiro ja aberto.
 * Linhas invalidas (formato, hora fora de 0-23, valor fora de TEMP_MIN..TEMP_MAX) sao contadas em
 * *invalidas e saltadas.
 * @return 1 se leu uma leitura, 0 no fim do ficheiro
 */
int lerProximaLeitura(FILE *f, Leitura *l, int *invalidas);

/** Acrescenta uma linha id;nome;hora;valor;limite a alarmes.log (modo "a"). @return OK ou ERRO_FICHEIRO */
Erro registarAlarmeLog(const char *nome, const Alarme *a, const char *nomeSensor);

/** Grava o relatorio com as estatisticas. @return OK ou ERRO_FICHEIRO */
Erro escreverRelatorio(const char *nome, const ItemSensor v[], int n,
                       int leituras, int rejeitadas, int alarmes);

#endif
