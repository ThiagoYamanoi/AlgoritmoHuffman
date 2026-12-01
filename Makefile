CC = gcc
CFLAGS = -std=c99 -Wall -Wextra

all: programa

programa: main.c 
	$(CC) $(CFLAGS) main.c -o programa

clean:
	rm -f programa
