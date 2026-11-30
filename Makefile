CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -g -I.
SANFLAGS = -fsanitize=address,undefined
LDLIBS := -lcmocka

BIN_DIR = bin
OBJ_DIR = obj
SRC_DIR = src

TARGET = $(BIN_DIR)/treestats
TESTS := $(patsubst test/%.c,$(BIN_DIR)/%,$(wildcard test/test_*.c))

.PHONY: all clean test memtest

all: $(TARGET)

memtest: clean
	$(MAKE) CFLAGS="$(CFLAGS) $(SANFLAGS)" test

test: $(TESTS)
	@for t in $(TESTS); do ./$$t || exit 1; done

$(BIN_DIR)/%: test/%.c $(OBJ_DIR)/bst.o | $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDLIBS)

$(TARGET): $(OBJ_DIR)/treestats.o $(OBJ_DIR)/bst.o | $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN_DIR) $(OBJ_DIR):
	@mkdir -p $@

clean:
	rm -rf $(BIN_DIR) $(OBJ_DIR)

