#include "token.h"
#include <string.h>

Token construct_token(TokenType type, const char *start, int length, int line) {
    Token token;
    token.type = type;
    token.start = start;
    token.length = length;
    token.line = line;
    return token;
}

TokenType get_token_type_from_keyword(const char* start, int length) {
    #define MATCH(kw, type) \
        if (length == strlen(kw) && strncmp(start, kw, length) == 0) return type;
    
    MATCH("let", TOKEN_LET);
    MATCH("def", TOKEN_DEF);
    MATCH("return", TOKEN_RETURN);
    MATCH("if", TOKEN_IF);
    MATCH("else", TOKEN_ELSE);
    MATCH("while", TOKEN_WHILE);
    MATCH("print", TOKEN_PRINT);

    #undef MATCH
    return TOKEN_IDENT;
}
