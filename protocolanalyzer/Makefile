CC=gcc
CFLAGS=-O3 -Wall -pthread -march=native -D_GNU_SOURCE
SRCS=main.c ringbuf.c protocols.c
OBJS=$(SRCS:.c=.o)
TARGET=analyzer

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

main.o:      main.c ringbuf.h protocols.h
ringbuf.o:   ringbuf.c ringbuf.h
protocols.o: protocols.c protocols.h ringbuf.h

clean:
	rm -f $(TARGET) $(OBJS)

run: $(TARGET)
	./$(TARGET)

perf: $(TARGET)
	time ./$(TARGET) | tee perf.log

.PHONY: all clean run perf
