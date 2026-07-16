CC = gcc
CFLAGS = -Wall

all: lab7

lab7: lab7.c
	$(CC) $(CFLAGS) -o lab7 lab7.c

clean:
	rm -f lab7 output.log
