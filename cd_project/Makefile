# d:\cd_project\Makefile
# Makefile for the Data Cleaning DSL Compiler

# Compiler and flags
CC = gcc
CFLAGS = -g -Wall

# Executable name
TARGET = compiler

# Object files
OBJS = compiler.o parser.o lexer.o symbol_table.o

# Default target: build the compiler
all: $(TARGET)

# --- Final Linking Step ---
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# --- Generation Steps for Source Files ---

# To create parser.c AND parser.h, run bison on parser.y
# The -o parser.c is CRUCIAL for naming the output correctly.
parser.c parser.h: parser.y
	bison -d -v -o parser.c parser.y

# To create lexer.c, run flex on lexer.l.
# This rule depends on parser.h because lexer.l includes it.
lexer.c: lexer.l parser.h
	flex -o lexer.c lexer.l

# --- Compilation Steps for Object Files ---

# compiler.o depends on compiler.c, codegen.h, symbol_table.h and the generated parser.h
compiler.o: compiler.c codegen.h parser.h symbol_table.h
	$(CC) $(CFLAGS) -c compiler.c

# parser.o depends on the generated parser.c (from bison) and codegen.h
parser.o: parser.c codegen.h
	$(CC) $(CFLAGS) -c parser.c

# lexer.o depends on the generated lexer.c (from flex) and parser.h
lexer.o: lexer.c parser.h
	$(CC) $(CFLAGS) -c lexer.c

# symbol_table.o depends on symbol_table.c and symbol_table.h
symbol_table.o: symbol_table.c symbol_table.h
	$(CC) $(CFLAGS) -c symbol_table.c

# Clean up all generated files
clean:
	rm -f $(TARGET) $(OBJS) parser.c parser.h lexer.c parser.output *.py cleaned_data.csv

# A convenience rule to build and run the compiler on the sample DSL
run: all
	./$(TARGET) cleaning.dsl

.PHONY: all clean run
