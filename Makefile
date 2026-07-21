CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -IH

TARGET = sniffer

SRC = $(shell find C -name '*.c')

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

run: $(TARGET)
	sudo ./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean