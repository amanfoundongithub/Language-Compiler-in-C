/**
 * This header file declares a Lexer, which destructs a code string
 * into tokens. This file defines the Lexer data structure and some 
 * functions to work on the Lexer.
 * 
 * 
 * @author amanfoundongithub
 * @version 1.2.1
 * 
 */
#ifndef LEXER_H_
#define LEXER_H_

#include "../token/token.h"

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
Lexer lexer_init(const char* src);

/**
 * Advances to next token for the given lexer, returning the
 * current token in process.
 * 
 * @param lex The lexer to be processed
 */
Token lexer_next_token(Lexer* lex);

#endif 