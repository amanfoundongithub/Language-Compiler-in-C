/**
 * Header file that contains declaration for the Program Parser to 
 * construct an AST tree for processing and converting to assembly
 * code.
 * 
 * @version 1.3.1
 * @author amanfoundongithub
 */
#ifndef PARSER_H_
#define PARSER_H_

#include "../lexer/lexer.h"
#include "../ast/ast.h"

typedef struct {
    Lexer* lexer;
    Token current;
} Parser;

ASTNode *parse_program(Lexer *lex);

#endif