.PHONY: all clean benchmark test

CC = gcc
CFLAGS = -Wall -Wextra -Isrc/deque
TARGET = main.exe

DQ_SRCS = src/deque/deque.c \
          src/deque/bubble_sort.c \
          src/deque/heap_sort.c
DQ_OBJS = $(DQ_SRCS:.c=.o)

MAIN_OBJS = src/main.o $(DQ_OBJS)
BENCH_OBJS = tests/bench.o $(DQ_OBJS)
TEST_OBJS = tests/test_deque.o $(DQ_OBJS)

all: $(TARGET)

$(TARGET): $(MAIN_OBJS)
	$(CC) $^ -o $@

benchmark: benchmark.exe

benchmark.exe: $(BENCH_OBJS)
	$(CC) $^ -o $@

test: test_deque.exe
	./test_deque.exe

test_deque.exe: $(TEST_OBJS)
	$(CC) $^ -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(MAIN_OBJS) $(BENCH_OBJS) $(TEST_OBJS): src/deque/deque.h

clean:
	rm -f $(MAIN_OBJS) tests/bench.o tests/test_deque.o $(TARGET) test_deque.exe benchmark.exe