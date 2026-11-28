#ifndef CONSTANTS_H_
#define CONSTANTS_H_

#include <stdio.h>

// Standard valued for reference
#define MAX_SIZE_OF_VAR 63
#define MAX_SIZE_OF_VAR_LIT 64
#define MAX_PARAMS_OF_FUNC 8

// Error strings
#define OUT_OF_MEMORY_EXCEPTION_MESSAGE(func) "FATAL EXCEPTION during " func ": Out of Memory Error Encountered!!! Aborting.\n"
#define MAX_VARIABLES_EXCEEDED_EXCEPTION_MESSAGE  "FATAL EXCEPTION during function declaration. Exceeded more than 8 variables!!! Aborting.\n"

#define PRINT_SYNTAX_ERROR_MESSAGE(line, msg, type) \
    fprintf(stderr, "Syntax Error [Line %d]: %s (got token type: %d)\n", (line), (msg), (type))

#define PRINT_EXPRESSION_EXPECTED_MESSAGE(line) \
    fprintf(stderr, "Syntax Error [Line %d]: Expected expression\n", (line))

#define PRINT_ASSIGNMENT_ERROR_MESSAGE(line, length, start) \
    fprintf(stderr, "Syntax Error [Line %d]: Expected '=' assignment after identifier '%.*s'\n", (line), (length), (start))

#define PRINT_UNEXPECTED_STATEMENT_MESSAGE(line, type) \
    fprint(stderr, "Syntax Error [Line %d]: Unexpected statement token %d\n", (line), (type))
    

#endif