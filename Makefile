CC = gcc

CFLAGS = -Wall -Wextra -O2
LDFLAGS =

TARGET = shell

SRC = main.c functions.c
OBJ = $(SRC:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET)

re: clean all

.PHONY: all run clean re