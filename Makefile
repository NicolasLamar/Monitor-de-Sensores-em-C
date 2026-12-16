# Compilar com:  make   (ou mingw32-make no Windows)
CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99 -g
MODULOS = erros.c sensor.c fila.c pilha.c estatisticas.c pesquisa.c ordenacao.c ficheiros.c monitor.c

all: monitor testes

monitor: main.c entrada.c $(MODULOS)
	$(CC) $(CFLAGS) main.c entrada.c $(MODULOS) -o monitor

testes: testes.c $(MODULOS)
	$(CC) $(CFLAGS) testes.c $(MODULOS) -o testes -lm

teste: testes
	./testes

clean:
	rm -f monitor testes monitor.exe testes.exe
