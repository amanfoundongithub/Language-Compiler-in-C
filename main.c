// main.c
#include <stdio.h>
#include "token.h"

// Forward declaration from lexer.c
typedef struct {
    const char *src;
    int pos;
    int line;
} Lexer;

Lexer init_lexer(const char *source);
Token lexer_next_token(Lexer *lex);

const char *token_name(TokenType type) {
    switch (type) {
        case TOKEN_EOF:       return "EOF";
        case TOKEN_IDENT:     return "IDENTIFIER";
        case TOKEN_INT:       return "INT_LITERAL";
        case TOKEN_LET:       return "KEYWORD_LET";
        case TOKEN_DEF:       return "KEYWORD_DEF";
        case TOKEN_RETURN:    return "KEYWORD_RETURN";
        case TOKEN_IF:        return "KEYWORD_IF";
        case TOKEN_ELSE:      return "KEYWORD_ELSE";
        case TOKEN_WHILE:     return "KEYWORD_WHILE";
        case TOKEN_PLUS:      return "+";
        case TOKEN_MINUS:     return "-";
        case TOKEN_STAR:      return "*";
        case TOKEN_SLASH:     return "/";
        case TOKEN_ASSIGN:    return "=";
        case TOKEN_EQ:        return "==";
        case TOKEN_NEQ:       return "!=";
        case TOKEN_LT:        return "<";
        case TOKEN_GT:        return ">";
        case TOKEN_LPAREN:    return "(";
        case TOKEN_RPAREN:    return ")";
        case TOKEN_LBRACE:    return "{";
        case TOKEN_RBRACE:    return "}";
        case TOKEN_COMMA:     return ",";
        case TOKEN_SEMICOLON: return ";";
        default:              return "UNKNOWN";
    }
}

int main(void) {
    const char *code = 
        "// A simple program\n"
        "def main() {\n"
        "    let x = 5;\n"
        "    let y = x + 10;\n"
        "    return y;\n"
        "}\n";

    printf("Source Code:\n%s\n---\nTokens:\n", code);

    Lexer lex = init_lexer(code);
    Token token;

    do {
        token = lexer_next_token(&lex);
        printf("[Line %d] %-15s '%.*s'\n", 
               token.line, 
               token_name(token.type), 
               token.length, 
               token.start);
    } while (token.type != TOKEN_EOF);

    return 0;
}