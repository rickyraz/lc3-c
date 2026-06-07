CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude
TARGET = build/app
SRC = src/main.c

all:
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)
