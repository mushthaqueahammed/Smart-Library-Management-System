CC = gcc
CFLAGS = -std=c11 -pedantic -Wall -Wextra -MMD -MP
TARGET = Smart_Library

SRCS = src/book_db.c src/file.c src/main.c src/misc.c src/queue.c src/stack.c
OBJS = $(SRCS:.c=.o)
DEPS = $(OBJS:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) $(DEPS)

clean-windows:
	del /Q src\book_db.o src\file.o src\main.o src\misc.o src\queue.o src\stack.o src\book_db.d src\file.d src\main.d src\misc.d src\queue.d src\stack.d Smart_Library.exe Smart_Library

-include $(DEPS)

.PHONY: all clean clean-windows
