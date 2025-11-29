CC = gcc
CFLAGS = -Wall -g

all: server

server: server.c src/suspiciousHandlerLogic.c
	$(CC) $(CFLAGS) -o server server.c src/suspiciousHandlerLogic.c

clean:
	rm -f server *.o
