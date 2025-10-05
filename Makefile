CC = gcc
CFLAGS = -Wall -Wextra -O2
TARGET = tic_tac_toe
SRC = src/tic_tac_toe.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $(SRC)

clean:
	rm -f $(TARGET)
