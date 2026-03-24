# ===================================================================
# Makefile – Sudoku Validator
# ===================================================================
#
# Targets
#   make          →  build the release binary  (./sudoku)
#   make debug    →  build with debug symbols  (./sudoku_debug)
#   make clean    →  remove all generated files
#   make run      →  build + run with sample input
#   make help     →  print this message
#
# Usage
#   echo "5 3 4 6 7 8 9 1 2 ..." | ./sudoku
#   ./sudoku < test_valid.txt
# ===================================================================

CC      = gcc
TARGET  = sudoku

# Source files – add new .c files here and they are compiled automatically
SRCS    = main.c sudoku.c

# Object files are derived from source files (main.c → main.o, etc.)
OBJS    = $(SRCS:.c=.o)

# ---- flags ---------------------------------------------------------
CFLAGS_COMMON = -Wall -Wextra -Wpedantic -std=c11
CFLAGS        = $(CFLAGS_COMMON) -O2             # release: optimised
CFLAGS_DEBUG  = $(CFLAGS_COMMON) -g3 -O0 -fsanitize=address,undefined

# -pthread is needed both at compile time (for types) and link time (for lib)
LDFLAGS = -pthread


# ===================================================================
# Default target: build the release binary
# ===================================================================
all: $(TARGET)

# Link step: combine all .o files into the final executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^
	@echo "Built: $(TARGET)"

# Compile step: turn each .c into a .o
#   $<  = the .c file (first prerequisite)
#   $@  = the .o file (the target)
%.o: %.c sudoku.h
	$(CC) $(CFLAGS) -c $< -o $@


# ===================================================================
# Debug build (separate binary so it does not overwrite the release one)
# ===================================================================
debug: CFLAGS = $(CFLAGS_DEBUG)
debug: $(SRCS) sudoku.h
	$(CC) $(CFLAGS_DEBUG) $(LDFLAGS) -o $(TARGET)_debug $(SRCS)
	@echo "Built: $(TARGET)_debug  (AddressSanitizer + UBSan enabled)"


# ===================================================================
# Quick test with a known-valid grid
# ===================================================================
VALID_INPUT = \
5 3 4 6 7 8 9 1 2 \
6 7 2 1 9 5 3 4 8 \
1 9 8 3 4 2 5 6 7 \
8 5 9 7 6 1 4 2 3 \
4 2 6 8 5 3 7 9 1 \
7 1 3 9 2 4 8 5 6 \
9 6 1 5 3 7 2 8 4 \
2 8 7 4 1 9 6 3 5 \
3 4 5 2 8 6 1 7 9

run: all
	@echo "--- running with a valid sudoku grid ---"
	@echo "$(VALID_INPUT)" | ./$(TARGET)


# ===================================================================
# Housekeeping
# ===================================================================
clean:
	rm -f $(OBJS) $(TARGET) $(TARGET)_debug
	@echo "Cleaned."

help:
	@echo ""
	@echo "  make          build release binary (./sudoku)"
	@echo "  make debug    build with AddressSanitizer + debug symbols"
	@echo "  make run      build and run a built-in valid test"
	@echo "  make clean    remove binaries and object files"
	@echo ""

# These targets are not files – always run them when requested
.PHONY: all debug run clean help
