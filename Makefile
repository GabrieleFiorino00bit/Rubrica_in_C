CC = gcc
CFLAGS = -std=gnu99 -Wall

all: rubrica

rubrica: rubrica.c
	$(CC) $(CFLAGS) -o rubrica rubrica.c

clean:
	rm -f rubrica

.PHONY: all clean
