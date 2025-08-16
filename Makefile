C_SOURCES = $(wildcard *.c)
HEADERS = $(wildcard *.h)
OBJ = ${C_SOURCES:.c=.o}
C_FLAGS = -O3 --std=c99 -Wall -Wpedantic -Wextra
CC = clang

all: cdnd

%.o: %.c
	${CC} ${C_FLAGS} -c -o $@ $^

cdnd: ${OBJ}
	${CC} ${C_FLAGS} -o $@ $^

run:
	./cdnd "1d6+8"

test:
	./cdnd "1d6+8"

clean:
	rm -f *.o 
	rm -f cdnd
