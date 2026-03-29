CC = clang
CFLAGS = -Iinclude -Wall -Wextra -Wpedantic -std=c11
LDFLAGS = -lm

SRC = src/vector.c src/matrix.c src/solver.c src/numerical.c
MAIN = main.c
TESTS = tests/tests.c

.PHONY: all run test clean

all: demo tests_run

demo:
	$(CC) $(CFLAGS) $(SRC) $(MAIN) -o demo $(LDFLAGS)

tests_run:
	$(CC) $(CFLAGS) $(SRC) $(TESTS) -o tests_run $(LDFLAGS)

run: demo
	./demo

test: tests_run
	./tests_run

clean:
	rm -f demo tests_run *.o
