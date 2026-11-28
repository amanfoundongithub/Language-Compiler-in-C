# Compiler & Flags
CC      := gcc
CFLAGS  := -Wall -Wextra -std=c11 -O2
LDFLAGS :=

# Target Executable
TARGET  := myc

# Source Files and Object Files
SRCS    := main.c lexer/lexer.c parser/parser.c ast/ast.c codegen/codegen.c token/token.c utils/utils.c
OBJS    := $(SRCS:.c=.o)

# Header Dependencies
HDRS    := lexer/lexer.h parser/parser.h ast/ast.h codegen/codegen.h token/token.h utils/utils.h utils/constants.h

# Default Rule: Build the compiler
all: $(TARGET)

# Link the final compiler binary
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

# Compile C source files into object files
%.o: %.c $(HDRS)
	$(CC) $(CFLAGS) -c $< -o $@

# Run an end-to-end test (compile source -> assemble with clang -> execute)
test: $(TARGET)
	./$(TARGET) > out.s
	clang out.s -o program
	./program

# Clean build artifacts and compiler output
clean:
	rm -f $(OBJS) $(TARGET) program out.s mylang_lexer mylang_parser

.PHONY: all clean test