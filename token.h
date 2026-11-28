/**
 * Header file containing the token types and their definition.
 * The file is used and shared across the entire project so that token 
 * definition stays consistent across whole codebase. 
 * 
 * Contains definitions for TokenType and Token for reference.
 * 
 * @author amanfoundongithub
 * @version 1.1.0
 * 
 */
#ifndef TOKEN_H_
#define TOKEN_H_

/**
 * Defines different types of tokens available in our code base. Use this reference 
 * for capturing different types of token, and what lexus they need.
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

/**
 * Defines a token interface for our call stack.
 */
typedef struct {
    TokenType type;
    const char *start; 
    int length; 
    int line;
} Token;

/**
 * Constructs token from parameters from following parameter(s) list.
 * 
 * @param type The type of token
 * @param start the start of the token
 * @param length the length of the token
 * @param line the line at which the token is present.
 */
static Token     construct_token(TokenType type, const char *start, int length, int line);

/**
 * Maps the keyword to the token type.
 * 
 * @param start The start of the token string
 * @param length The length of the token
 */
static TokenType get_token_type_from_keyword(const char* start, int length);

#endif 