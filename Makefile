CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c11 -g -I.

TEST_DIR = tests
TEST_BIN = test_str_view
TEST_SRC = $(TEST_DIR)/test_str_view.c
HEADER = str_view.h

.PHONY: all test clean

all: test

$(TEST_BIN): $(TEST_SRC) $(HEADER)
	$(CC) $(CFLAGS) $(TEST_SRC) -o $@

test: $(TEST_BIN)
	./$(TEST_BIN)

clean:
	rm -f $(TEST_BIN)
