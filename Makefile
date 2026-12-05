all: app

app: main.o candidate.o
gcc main.o candidate.o -o app

main.o: main.c candidate.h
gcc -c main.c

candidate.o: candidate.c candidate.h
gcc -c candidate.c

clean:
 rm -f *.o app
