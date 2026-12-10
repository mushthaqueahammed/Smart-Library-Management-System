CC = gcc
CFLAGS = -std=c11 -pedantic -Wall -Wextra
TARGET = Smart_Library

SRCS = src/book_db.c src/file.c src/main.c src/misc.c src/queue.c src/stack.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
