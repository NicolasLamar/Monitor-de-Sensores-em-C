/* config.h - constantes partilhadas por todos os modulos */
#ifndef CONFIG_H
#define CONFIG_H

#define MAX_SENSORES 20      /* linhas da matriz */
#define HORAS        24      /* colunas da matriz (hora 0 a 23) */
#define TAM_NOME     30      /* nome do sensor, incluindo o '\0' */
#define TEMP_MIN     (-55.0f) /* leitura valida minima (graus C) */
#define TEMP_MAX     150.0f  /* leitura valida maxima (graus C) */

#endif
