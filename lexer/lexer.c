#include <stdbool.h>
#include <ctype.h>

#include "lexer.h"
#include "../utils/utils.h"

static char peek(Lexer* lex) {
    return lex->src[lex->pos];
}

static char peek_next(Lexer* lex) {
    if(peek(lex) == END_OF_STR) {
        return END_OF_STR;
    }
    return lex->src[lex->pos + 1];
}

static char advance(Lexer* lex) {
    char c = peek(lex);
    if(c != END_OF_STR) {
        lex->pos++;
        if(c == END_OF_LINE) {
            lex->line++;
        }
    }
    return c;
}

static void skip_whitespace_and_comments(Lexer* lex) {
    while(true) {
        char c = peek(lex);
        if(is_whitespace_character(c)) {
            advance(lex);
        } else if(c == COMMENT_START && peek_next(lex) == COMMENT_START) {
            while(!is_end_of_line_or_str(peek(lex))) {
                advance(lex);
            }
        } else {
            break;
        }
    }
}

Lexer lexer_init(const char* source) {
    Lexer lex;
    lex.src = source;
    lex.pos = 0;
    lex.line = 1;
    return lex;
}

Token lexer_next_token(Lexer* lex) {
    skip_whitespace_and_comments(lex);
    const char* start = &lex->src[lex->pos];
    if(peek(lex) == END_OF_STR) {
        return construct_token(TOKEN_EOF, start, 0, lex->line);
    }
    char c = advance(lex);
    if(isdigit(c)) {
        while(isdigit(peek(lex))) {
            advance(lex);
        }
        return construct_token(TOKEN_INT, start, (int)(&lex->src[lex->pos] - start), lex->line);
    }
    if(isalpha(c) || c == '_') {
        while (isalnum(peek(lex)) || peek(lex) == '_') {
            advance(lex);
        }
        int length = (int)(&lex->src[lex->pos] - start);
        TokenType type = get_token_type_from_keyword(start, length);
        return construct_token(type, start, length, lex->line);
    }
    switch (c) {
        case '+': return construct_token(TOKEN_PLUS, start, 1, lex->line);
        case '-': return construct_token(TOKEN_MINUS, start, 1, lex->line);
        case '*': return construct_token(TOKEN_STAR, start, 1, lex->line);
        case '/': return construct_token(TOKEN_SLASH, start, 1, lex->line);
        case '(': return construct_token(TOKEN_LPAREN, start, 1, lex->line);
        case ')': return construct_token(TOKEN_RPAREN, start, 1, lex->line);
        case '{': return construct_token(TOKEN_LBRACE, start, 1, lex->line);
        case '}': return construct_token(TOKEN_RBRACE, start, 1, lex->line);
        case ',': return construct_token(TOKEN_COMMA, start, 1, lex->line);
        case ';': return construct_token(TOKEN_SEMICOLON, start, 1, lex->line);
        case '=':
            if (peek(lex) == '=') {
                advance(lex);
                return construct_token(TOKEN_EQ, start, 2, lex->line);
            }
            return construct_token(TOKEN_ASSIGN, start, 1, lex->line);

        case '!':
            if (peek(lex) == '=') {
                advance(lex);
                return construct_token(TOKEN_NEQ, start, 2, lex->line);
            }
            return construct_token(TOKEN_UNKNOWN, start, 1, lex->line);

        case '<': return construct_token(TOKEN_LT, start, 1, lex->line);
        case '>': return construct_token(TOKEN_GT, start, 1, lex->line);

        default:
            return construct_token(TOKEN_UNKNOWN, start, 1, lex->line);
    }
}