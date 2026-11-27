#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#include "token.h"


typedef struct {
    const char* src;
    int pos;
    int line;
} Lexer;

Lexer init_lexer(const char* source) {
    Lexer lex;
    lex.src = source;
    lex.pos = 0;
    lex.line = 1;
    return lex;
}

static char peek(Lexer* lex) {
    return lex->src[lex->pos];
}

static char peek_next(Lexer* lex) {
    if(peek(lex) == '\0') {
        return '\0';
    }
    return lex->src[lex->pos + 1];
}

static char advance(Lexer* lex) {
    char c = peek(lex);
    if(c != '\0') {
        lex->pos++;
        if(c == '\n') {
            lex->line++;
        }
    }
    return c;
}

static Token create_token(Lexer* lex, TokenType type, const char *start, int length) {
    Token token;
    token.type = type;
    token.start = start;
    token.length = length;
    token.line = lex->line;
    return token;
}

static bool is_whitespace_character(char c) {
    if(c == ' ') {
        return true;
    }
    if(c == '\t') {
        return true;
    }
    if(c == '\r') {
        return true;
    }
    if(c == '\n') {
        return true;
    }
    return false;
}


static void skip_whitespace_and_comments(Lexer* lex) {
    while(true) {
        char c = peek(lex);
        if(is_whitespace_character(c)) {
            advance(lex);
        } else if(c == '/' && peek_next(lex) == '/') {
            while(peek(lex) != '\n' && peek(lex) != '\0') {
                advance(lex);
            }
        } else {
            break;
        }
    }
}

static TokenType check_keyword(const char* start, int length) {
    #define MATCH(kw, type) \
        if (length == strlen(kw) && strncmp(start, kw, length) == 0) return type;
    
    MATCH("let", TOKEN_LET);
    MATCH("def", TOKEN_DEF);
    MATCH("return", TOKEN_RETURN);
    MATCH("if", TOKEN_IF);
    MATCH("else", TOKEN_ELSE);
    MATCH("while", TOKEN_WHILE);

    #undef MATCH
    return TOKEN_IDENT;
}

Token lexer_next_token(Lexer* lex) {
    skip_whitespace_and_comments(lex);
    const char* start = &lex->src[lex->pos];
    if(peek(lex) == '\0') {
        return create_token(lex, TOKEN_EOF, start, 0);
    }
    char c = advance(lex);
    if(isdigit(c)) {
        while(isdigit(peek(lex))) {
            advance(lex);
        }
        return create_token(lex, TOKEN_INT, start, (int)(&lex->src[lex->pos] - start));
    }
    if(isalpha(c) || c == '_') {
        while (isalnum(peek(lex)) || peek(lex) == '_') {
            advance(lex);
        }
        int length = (int)(&lex->src[lex->pos] - start);
        TokenType type = check_keyword(start, length);
        return create_token(lex, type, start, length);
    }
    switch (c) {
        case '+': return create_token(lex, TOKEN_PLUS, start, 1);
        case '-': return create_token(lex, TOKEN_MINUS, start, 1);
        case '*': return create_token(lex, TOKEN_STAR, start, 1);
        case '/': return create_token(lex, TOKEN_SLASH, start, 1);
        case '(': return create_token(lex, TOKEN_LPAREN, start, 1);
        case ')': return create_token(lex, TOKEN_RPAREN, start, 1);
        case '{': return create_token(lex, TOKEN_LBRACE, start, 1);
        case '}': return create_token(lex, TOKEN_RBRACE, start, 1);
        case ',': return create_token(lex, TOKEN_COMMA, start, 1);
        case ';': return create_token(lex, TOKEN_SEMICOLON, start, 1);
        case '=':
            if (peek(lex) == '=') {
                advance(lex);
                return create_token(lex, TOKEN_EQ, start, 2);
            }
            return create_token(lex, TOKEN_ASSIGN, start, 1);

        case '!':
            if (peek(lex) == '=') {
                advance(lex);
                return create_token(lex, TOKEN_NEQ, start, 2);
            }
            return create_token(lex, TOKEN_UNKNOWN, start, 1);

        case '<': return create_token(lex, TOKEN_LT, start, 1);
        case '>': return create_token(lex, TOKEN_GT, start, 1);

        default:
            return create_token(lex, TOKEN_UNKNOWN, start, 1);
    }
}


