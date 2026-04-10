CC = gcc
CFLAGS = -Wall -Wextra -Iapp_build
SRC = app_build/deck.c app_build/main.c
OBJ = $(SRC:.c=.o)
TARGET = libdeck39_test

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f app_build/*.o $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
