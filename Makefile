CC = gcc
CPPFLAGS = -I$(INC_DIR)
CFLAGS = -std=c17 -Wall -Wextra -g
SANFLAGS = -fsanitize=address,undefined
COVFLAGS = --coverage
LDLIBS = -lcmocka

BIN_DIR = bin
OBJ_DIR = obj
SRC_DIR = src
INC_DIR = include
TEST_DIR = test
COV_DIR = coverage

TARGET = $(BIN_DIR)/treestats
TESTS := $(patsubst $(TEST_DIR)/%.c,$(BIN_DIR)/%,$(wildcard $(TEST_DIR)/test_*.c))

.PHONY: all clean test

all: $(TARGET)

test: $(TESTS) | $(COV_DIR)
	@rm -f $(BIN_DIR)/*.gcda
	@for t in $(TESTS); do ./$$t || exit 1; done
	@gcovr --root . --filter $(SRC_DIR)/ --txt --txt-metric branch \
		--html-details $(COV_DIR)/index.html --print-summary $(BIN_DIR)

$(BIN_DIR)/test_%: $(TEST_DIR)/test_%.c $(SRC_DIR)/bst.c $(INC_DIR)/bst.h | $(BIN_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SANFLAGS) $(COVFLAGS) $(filter %.c,$^) -o $@ $(LDLIBS)

$(TARGET): $(OBJ_DIR)/treestats.o $(OBJ_DIR)/bst.o | $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(INC_DIR)/bst.h | $(OBJ_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(BIN_DIR) $(OBJ_DIR) $(COV_DIR):
	@mkdir -p $@

clean:
	rm -rf $(BIN_DIR) $(OBJ_DIR) $(COV_DIR)
