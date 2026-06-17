CC = gcc
CFLAGS = -Wall -Wextra -g
TARGET = snake

all: $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) main.c -o $(TARGET) -lncurses

clean:
	rm -f $(TARGET)