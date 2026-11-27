#ifndef TOKEN_H_
#define TOKEN_H_

typedef enum {
    TOKEN_EOF = 0,

    TOKEN_INT,
    TOKEN_IDENT,

    TOKEN_LET,
    TOKEN_DEF,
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
    TOKEN_RBRACE,
    TOKEN_COMMA,

    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    TokenType type;
    const char *start; 
    int length; 
    int line;
} Token;

#endif 