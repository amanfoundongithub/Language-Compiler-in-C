/**
 * Header file containing the token types and their definition.
 * The file is used and shared across the entire project so that token 
 * definition stays consistent across whole codebase. 
 * 
 * Contains definitions for TokenType and Token, along with a helper method
 * to construct a token for the lexer.
 * 
 * @author amanfoundongithub
 * @version 1.1.0
 * 
 */
#ifndef TOKEN_H_
#define TOKEN_H_

/**
 * Defines different types of tokens available in our code base.
 */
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
    TOKEN_PRINT,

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