CC = gcc
CFLAGS = -Wall -Wextra -std=c99
LDLIBS = -lm

SRC = main.c personagem.c mapa.c turno.c
HDR = personagem.h mapa.h turno.h

.PHONY: all clean

all: jogo

jogo: $(SRC) $(HDR)
	$(CC) $(CFLAGS) $(SRC) -o jogo $(LDLIBS)

clean:
	rm -f jogo jogo.exe
