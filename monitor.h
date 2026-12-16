/* monitor.h - junta sensores, fila, matriz e pilha de alarmes */
#ifndef MONITOR_H
#define MONITOR_H

#include "erros.h"
#include "sensor.h"
#include "fila.h"
#include "pilha.h"
#include "estatisticas.h"

typedef struct {
    Sensor *sensores;           /* lista ligada, ordenada por id */
    Matriz matriz;              /* leituras sensor x hora */
    Pilha alarmes;              /* alarmes por retirar; o topo e o mais recente */
    Fila fila;                  /* buffer de entrada das leituras */
    char ficheiroLog[128];      /* alarmes.log; vazio = nao registar */
    int leituras;               /* leituras validas guardadas na matriz */
    int rejeitadas;             /* leituras invalidas ou de sensores inexistentes */
    int alarmesGerados;         /* leituras acima do limite */
    int alarmesPerdidos;        /* alarmes que nao couberam na pilha */
    int falhasLog;              /* alarmes que nao foram gravados em alarmes.log */
} Monitor;

/** Inicia o monitor. @param ficheiroLog caminho do alarmes.log (ou NULL para nao registar) */
void monitorIniciar(Monitor *m, const char *ficheiroLog);

/** Liberta a lista de sensores. */
void monitorLibertar(Monitor *m);

/** Insere um sensor (valida duplicados e limite de sensores). */
Erro monitorInserirSensor(Monitor *m, int id, const char *nome, float limite);

/** Remove um sensor e apaga a sua linha da matriz. */
Erro monitorRemoverSensor(Monitor *m, int id);

/** Carrega sensores.csv para a lista (ver carregarSensores). */
Erro monitorCarregarSensores(Monitor *m, const char *ficheiro, int *lidos, int *invalidos);

/**
 * Le as leituras do ficheiro para a fila circular e processa-as pela ordem de chegada: cada leitura vai
 * para a matriz e, se ultrapassar o limite, gera um alarme (pilha e alarmes.log).
 * Quando a fila enche, e processada antes de continuar a ler. Reinicia matriz, pilha e contadores.
 * @return OK ou ERRO_FICHEIRO
 */
Erro monitorProcessarLeituras(Monitor *m, const char *ficheiro);

/**
 * Preenche v (com pelo menos MAX_SENSORES elementos) com as estatisticas de cada sensor, por ordem de id.
 * @return o numero de sensores
 */
int monitorConstruirItens(const Monitor *m, ItemSensor v[]);

/**
 * Procura um sensor pelo id com pesquisa binaria (sobre um array de ids copiado da lista ordenada).
 * @return o sensor, ou NULL se nao existir
 */
Sensor *monitorPesquisarSensor(const Monitor *m, int id);

#endif
