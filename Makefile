CC = gcc
CFLAGS = -Wall -Wextra

all: app

app: main.o candidate.o
 $(CC) $(CFLAGS) main.o candidate.o -o app

main.o: main.c candidate.h
 $(CC) $(CFLAGS) -c main.c

candidate.o: candidate.c candidate.h
 $(CC) $(CFLAGS) -c candidate.c

clean:
 rm -f *.o app
