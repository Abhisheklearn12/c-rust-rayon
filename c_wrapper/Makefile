
# Makefile for building C program that uses Rust FFI library

# Compiler
CC = clang

# Rust library name (without lib prefix and extension)
RUST_LIB = rayon_c

# Paths
RUST_LIB_PATH = ../target/release
C_SOURCES = main.c
TARGET = main

# Flags
CFLAGS = -L$(RUST_LIB_PATH) -l$(RUST_LIB) -lpthread -I.

# Default target
all: $(TARGET)

# Build the C executable
$(TARGET): $(C_SOURCES)
	$(CC) $(C_SOURCES) $(CFLAGS) -o $(TARGET)

# Run the program
run: $(TARGET)
	@echo "Running program..."
	@LD_LIBRARY_PATH=$(RUST_LIB_PATH) ./$(TARGET)

# Clean build
clean:
	rm -f $(TARGET)
