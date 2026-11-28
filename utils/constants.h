/**
 * 
 * The header file contains utility constants and macros that allow
 * for centralized handling of errors and value.
 * 
 * @version 1.4.0
 * @author amanfoundongithub
 * 
 */
#ifndef CONSTANTS_H_
#define CONSTANTS_H_

#include <stdio.h>

// Standard valued for reference
#define MAX_SIZE_OF_VAR 63
#define MAX_SIZE_OF_VAR_LIT 64
#define MAX_PARAMS_OF_FUNC 8

/**
 * 
 * Printing all the errors to standard error outlook
 * These macros allow for nice definitions and replace when the
 * compiler complies.
 * 
 */

#define PRINT_OUT_OF_MEMORY_EXCEPTION_MESSAGE(func) \
    fprintf(stderr, "FATAL Error: [%s] Out of Memory Error Encountered!!!\n", (func))

#define PRINT_MAX_VARIABLES_EXCEEDED_MESSAGE \
    fprintf(stderr, "FATAL Error: Maximum variables for a function exceeded (%d)\n", MAX_PARAMS_OF_FUNC)

#define PRINT_SYNTAX_ERROR_MESSAGE(line, msg, type) \
    fprintf(stderr, "Syntax Error [Line %d]: %s (got token type: %d)\n", (line), (msg), (type))

#define PRINT_EXPRESSION_EXPECTED_MESSAGE(line) \
    fprintf(stderr, "Syntax Error [Line %d]: Expected expression\n", (line))

#define PRINT_ASSIGNMENT_ERROR_MESSAGE(line, length, start) \
    fprintf(stderr, "Syntax Error [Line %d]: Expected '=' assignment after identifier '%.*s'\n", (line), (length), (start))

#define PRINT_UNEXPECTED_STATEMENT_MESSAGE(line, type) \
    fprintf(stderr, "Syntax Error [Line %d]: Unexpected statement token %d\n", (line), (type))
    

#endif