CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -g -I.

BIN_DIR = bin
OBJ_DIR = obj
SRC_DIR = src

TARGET = $(BIN_DIR)/treestats

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJ_DIR)/treestats.o $(OBJ_DIR)/bst.o | $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN_DIR) $(OBJ_DIR):
	@mkdir -p $@

clean:
	rm -rf $(BIN_DIR) $(OBJ_DIR)
