#ifndef PARSER_H_
#define PARSER_H_

#include "lexer.h"
#include "ast.h"

typedef struct {
    Lexer* lexer;
    Token current;
} Parser;

ASTNode *parse_program(Lexer *lex);

#endif