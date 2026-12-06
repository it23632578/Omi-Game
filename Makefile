CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = omi_game
SRCS = main.c cards.c file_handling.c computer.c game.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET) *.o