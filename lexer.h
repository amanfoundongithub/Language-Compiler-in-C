#ifndef LEXER_H_
#define LEXER_H_

#include "token.h"

typedef struct {
    const char* src;
    int pos;
    int line;
} Lexer;

/**
 * Creates a new lexer with the given source string.
 * 
 * @param src String to be parsed
 */
Lexer new_lexer(const char* src);

/**
 * Advances to next token for the given lexer, returning the
 * current token in process.
 * 
 * @param lex The lexer to be processed
 */
Token lexer_next_token(Lexer* lex);

#endif 