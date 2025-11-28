CC = gcc
CFLAGS = -fPIC -Wall -Wextra
LDFLAGS = -shared
DLFLAGS = -ldl
RPATH = -Wl,-rpath,.

all: libmath1.so libmath2.so program1 program2

libmath1.so: libmath1.o
	$(CC) $(LDFLAGS) -o $@ $^ -lm

libmath2.so: libmath2.o
	$(CC) $(LDFLAGS) -o $@ $^ -lm

libmath1.o: libmath1.c mathlib.h
	$(CC) $(CFLAGS) -c -o $@ $<

libmath2.o: libmath2.c mathlib.h
	$(CC) $(CFLAGS) -c -o $@ $<

program1: program1.c
	$(CC) $(RPATH) -o program1 program1.c -L. -lmath1 -lm

program2: program2.c
	$(CC) $(RPATH) -o program2 program2.c $(DLFLAGS)

clean:
	rm -f *.o *.so program1 program2

.PHONY: all clean