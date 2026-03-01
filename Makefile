CC = gcc
CFLAGS = -Wall -std=c99 -Iinclude
LDFLAGS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

SRC = src/main.c src/encryption.c
OBJ = $(SRC:.c=.o)
TARGET = SecureFileX

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f src/*.o $(TARGET)