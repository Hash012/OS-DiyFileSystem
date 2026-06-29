CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g -Iinclude
TARGET = simple_fs
SRC = src/main.c src/disk.c src/user.c src/file.c src/shell.c
OBJ = $(SRC:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(TARGET)

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET)
