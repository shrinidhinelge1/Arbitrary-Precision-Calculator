# ------------------------------------------------------------
#  Arbitrary Precision Calculator (APC) - Makefile
# ------------------------------------------------------------

CC      := gcc
CFLAGS  := -Wall -Wextra -std=c99 -Iinclude
TARGET  := apc

SRC_DIR := src
OBJ_DIR := build

SRCS    := $(wildcard $(SRC_DIR)/*.c)
OBJS    := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))

.PHONY: all clean run test

all: $(TARGET)

# Link
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# Compile each .c into build/*.o
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c include/apc.h | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Example: make run ARGS="123 + 456"
run: $(TARGET)
	./$(TARGET) $(ARGS)

test: $(TARGET)
	./tests/run_tests.sh

clean:
	rm -rf $(OBJ_DIR) $(TARGET) $(TARGET).exe
