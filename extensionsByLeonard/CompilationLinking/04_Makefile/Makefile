# TODO: Complete this Makefile

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -Iinclude
LDFLAGS =

# Directories
SRC_DIR = src
INC_DIR = include

# Source files
SRCS = $(SRC_DIR)/main.c $(SRC_DIR)/parser.c $(SRC_DIR)/lexer.c
OBJS = $(SRCS:.c=.o)

# Target executable
TARGET = myprogram

# Default target
all: $(TARGET)

# Link
$(TARGET): $(OBJS)
	# TODO: Add linking command
	@echo "TODO: Implement linking"

# Compile
%.o: %.c
	# TODO: Add compilation command
	@echo "TODO: Implement compilation"

# Debug build
debug: CFLAGS += -g -O0 -DDEBUG
debug: clean all

# Release build
release: CFLAGS += -O3 -DNDEBUG
release: clean all

# Clean
clean:
	# TODO: Remove generated files
	@echo "TODO: Implement clean"

.PHONY: all clean debug release
