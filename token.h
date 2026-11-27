#ifndef TOKEN_H_
#define TOKEN_H_

typedef enum {
    TOKEN_EOF,

    TOKEN_INT_LTL,
    TOKEN_IDENT,

    TOKEN_LET,
    TOKEN_RETURN,
    TOKEN_IF,
    TOKEN_ELSE,
    TOKEN_WHILE,

    TOKEN_PLUS, 
    TOKEN_MINUS,
    TOKEN_STAR,
    TOKEN_SLASH,
    TOKEN_ASSIGN,
    TOKEN_EQ,
    TOKEN_NEQ,
    TOKEN_LT,
    TOKEN_GT, 

    TOKEN_SEMICOLON,
    TOKEN_LPAREN,
    TOKEN_RPAREN,
    TOKEN_LBRACE,
    TOKEN_RBRACE
} TokenType;

typedef struct {
    TokenType type;
    char* lexeme;
    int length;
    int line;
} Token;

#endif 