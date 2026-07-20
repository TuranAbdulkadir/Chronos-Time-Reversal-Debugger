CC = gcc
CFLAGS = -O3 -Wall -Wextra

all: chronos

chronos: src/main.c
	$(CC) $(CFLAGS) -o chronos src/main.c

clean:
	rm -f chronos
