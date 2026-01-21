# Compiler
CC = gcc
CFLAGS = -Wall -Wextra -O2 -pthread -lm

# Targets (no executables will be uploaded)
TARGET_A = process_program
TARGET_B = thread_program

# Source files (FLAT STRUCTURE)
SRC_A = MT25086_Part_A_Program_A.c MT25086_Part_B_Workers.c
SRC_B = MT25086_Part_A_Program_B.c MT25086_Part_B_Workers.c

# Object files
OBJ_A = MT25086_Part_A_Program_A.o MT25086_Part_B_Workers.o
OBJ_B = MT25086_Part_A_Program_B.o MT25086_Part_B_Workers.o

# Default target
all: $(TARGET_A) $(TARGET_B)

# ===================== LINKING =====================

$(TARGET_A): $(OBJ_A)
	@echo "Linking $(TARGET_A)..."
	$(CC) $(CFLAGS) -o $(TARGET_A) $(OBJ_A) -lm
	@echo "✓ Build complete: $(TARGET_A)"

$(TARGET_B): $(OBJ_B)
	@echo "Linking $(TARGET_B)..."
	$(CC) $(CFLAGS) -o $(TARGET_B) $(OBJ_B) -lm
	@echo "✓ Build complete: $(TARGET_B)"

# ===================== COMPILING =====================

%.o: %.c
	@echo "Compiling $< ..."
	$(CC) $(CFLAGS) -c $< -o $@

# ===================== RUN (LOCAL ONLY) =====================
run_A: $(TARGET_A)
	./$(TARGET_A) cpu 2

run_B: $(TARGET_B)
	./$(TARGET_B) cpu 2

run: run_A run_B

# ===================== CLEAN =====================

clean:
	@echo "Cleaning build files..."
	rm -f *.o $(TARGET_A) $(TARGET_B) *.txt
	@echo "✓ Clean complete!"

rebuild: clean all

.PHONY: all clean rebuild run run_A run_B
