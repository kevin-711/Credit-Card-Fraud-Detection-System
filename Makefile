CC = gcc
CFLAGS = -Wall -g

all: server client

server: server.c suspiciousHandlerLogic.c
	$(CC) $(CFLAGS) -o server server.c suspiciousHandlerLogic.c

client: client.c
	$(CC) $(CFLAGS) -o client client.c

clean:
	rm -f server client *.o