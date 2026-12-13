.PHONY: all clean test benchmark

CC = gcc
CFLAGS = -Wall -Wextra -Isrc/deque

CORE_OBJS = src/deque/deque.o src/deque/bubble_sort.o src/deque/heap_sort.o

all: main.exe

main.exe: src/main.o $(CORE_OBJS)
	$(CC) $^ -o $@

test: test_deque.exe
	./test_deque.exe

test_deque.exe: tests/test_deque.o $(CORE_OBJS)
	$(CC) $^ -o $@ -lm

benchmark: benchmark.exe

benchmark.exe: tests/bench.o $(CORE_OBJS)
	$(CC) $^ -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

src/main.o tests/test_deque.o tests/bench.o: src/deque/deque.h

clean:
	-del /Q src\main.o src\deque\*.o tests\*.o src\*.exe *.exe 2>nul