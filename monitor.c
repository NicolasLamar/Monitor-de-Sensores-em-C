#include <string.h>
#include <stdio.h>
#include "monitor.h"
#include "ficheiros.h"
#include "pesquisa.h"

void monitorIniciar(Monitor *m, const char *ficheiroLog) {
    m->sensores = NULL;
    matrizIniciar(&m->matriz);
    pilhaIniciar(&m->alarmes);
    filaIniciar(&m->fila);
    m->ficheiroLog[0] = '\0';
    if (ficheiroLog != NULL) {
        strncpy(m->ficheiroLog, ficheiroLog, sizeof(m->ficheiroLog) - 1);
        m->ficheiroLog[sizeof(m->ficheiroLog) - 1] = '\0';
    }
    m->leituras = m->rejeitadas = 0;
    m->alarmesGerados = m->alarmesPerdidos = m->falhasLog = 0;
}

void monitorLibertar(Monitor *m) {
    m->sensores = sensorLibertar(m->sensores);
}

Erro monitorInserirSensor(Monitor *m, int id, const char *nome, float limite) {
    Erro e;
    m->sensores = sensorInserir(m->sensores, id, nome, limite, &e);
    return e;
}

Erro monitorRemoverSensor(Monitor *m, int id) {
    Sensor *s = sensorPesquisar(m->sensores, id);
    Erro e;
    if (s == NULL) return ERRO_INEXISTENTE;
    matrizLimparLinha(&m->matriz, s->linha);      /* antes do free */
    m->sensores = sensorRemover(m->sensores, id, &e);
    return e;
}

Erro monitorCarregarSensores(Monitor *m, const char *ficheiro, int *lidos, int *invalidos) {
    return carregarSensores(ficheiro, &m->sensores, lidos, invalidos);
}

/* Processa tudo o que esta na fila, pela ordem de chegada. */
static void processarFila(Monitor *m) {
    Leitura l;
    Sensor *s;
    Alarme a;

    while (desenfileirar(&m->fila, &l)) {
        s = sensorPesquisar(m->sensores, l.id);
        if (s == NULL) {                          /* sensor desconhecido */
            m->rejeitadas++;
            continue;
        }
        matrizRegistar(&m->matriz, s->linha, l.hora, l.valor);
        m->leituras++;

        if (l.valor > s->limite) {
            a.id = s->id;
            a.hora = l.hora;
            a.valor = l.valor;
            a.limite = s->limite;
            m->alarmesGerados++;
            if (!push(&m->alarmes, a))
                m->alarmesPerdidos++;
            if (m->ficheiroLog[0] != '\0'
                && registarAlarmeLog(m->ficheiroLog, &a, s->nome) != OK)
                m->falhasLog++;
        }
    }
}

Erro monitorProcessarLeituras(Monitor *m, const char *ficheiro) {
    FILE *f = fopen(ficheiro, "r");
    Leitura l;
    int invalidas = 0;

    if (f == NULL) return ERRO_FICHEIRO;

    matrizIniciar(&m->matriz);
    pilhaIniciar(&m->alarmes);
    filaIniciar(&m->fila);
    m->leituras = m->rejeitadas = 0;
    m->alarmesGerados = m->alarmesPerdidos = m->falhasLog = 0;

    while (lerProximaLeitura(f, &l, &invalidas)) {
        if (filaCheia(&m->fila))
            processarFila(m);                     /* esvazia o buffer antes de continuar */
        enfileirar(&m->fila, l);
    }
    fclose(f);
    processarFila(m);                             /* o que ficou na fila */
    m->rejeitadas += invalidas;
    return OK;
}

int monitorConstruirItens(const Monitor *m, ItemSensor v[]) {
    const Sensor *s;
    int n = 0;
    for (s = m->sensores; s != NULL && n < MAX_SENSORES; s = s->prox) {
        v[n].id = s->id;
        strcpy(v[n].nome, s->nome);
        v[n].limite = s->limite;
        v[n].n = matrizContar(&m->matriz, s->linha);
        v[n].media = v[n].minimo = v[n].maximo = 0;
        if (v[n].n > 0) {
            estMedia(&m->matriz, s->linha, &v[n].media);
            estMinimo(&m->matriz, s->linha, &v[n].minimo);
            estMaximo(&m->matriz, s->linha, &v[n].maximo);
        }
        n++;
    }
    return n;
}

Sensor *monitorPesquisarSensor(const Monitor *m, int id) {
    int ids[MAX_SENSORES], n = 0, pos;
    Sensor *ptr[MAX_SENSORES], *p;

    for (p = m->sensores; p != NULL && n < MAX_SENSORES; p = p->prox) {
        ids[n] = p->id;                           /* a lista esta ordenada por id */
        ptr[n] = p;
        n++;
    }
    pos = pesquisaBinaria(ids, n, id);
    return (pos < 0) ? NULL : ptr[pos];
}
