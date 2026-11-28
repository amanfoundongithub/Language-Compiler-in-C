#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser.h"

static void parser_advance(Parser* p) {
    p->current = lexer_next_token(p->lexer);
}

static Token parser_consume(Parser* p, TokenType type, const char* msg) {
    if(p->current.type != type) {
        fprintf(stderr, "Syntax Error [Line %d]: %s (got token type: %d)\n", p->current.line, msg, p->current.type);
        exit(EXIT_FAILURE);
    }
    Token t = p->current;
    parser_advance(p);
    return t;
}

static ASTNode *parse_expr(Parser *p);
static ASTNode *parse_stmt(Parser *p);
static ASTNode *parse_block(Parser *p);

static ASTNode* parse_primary(Parser* p) {
    if(p->current.type == TOKEN_INT) {
        long val = strtol(p->current.start, NULL, 10);
        parser_advance(p);
        return ast_new_int(val);
    }
    if(p->current.type == TOKEN_IDENT) {
        Token id = p->current;
        parser_advance(p);
        return ast_new_ident(id.start, id.length);
    }
    if(p->current.type == TOKEN_LPAREN) {
        parser_advance(p);
        ASTNode* expr = parse_expr(p);
        parser_consume(p, TOKEN_RPAREN, "Expected ')' after expression");
        return expr;
    }
    fprintf(stderr, "Syntax Error [Line %d]: Expected expression\n", p->current.line);
    exit(EXIT_FAILURE);
}

static ASTNode* parse_multiplicative(Parser* p) {
    ASTNode* left = parse_primary(p);
    while(p->current.type == TOKEN_STAR || p->current.type == TOKEN_SLASH) {
        TokenType op = p->current.type;
        parser_advance(p);
        ASTNode *right = parse_primary(p);
        left = ast_new_binary(op, left, right);
    }
    return left;
}

static ASTNode* parse_additive(Parser* p) {
    ASTNode *left = parse_multiplicative(p);
    while (p->current.type == TOKEN_PLUS || p->current.type == TOKEN_MINUS) {
        TokenType op = p->current.type;
        parser_advance(p);
        ASTNode *right = parse_multiplicative(p);
        left = ast_new_binary(op, left, right);
    }
    return left;
}

static ASTNode *parse_expr(Parser *p) {
    return parse_additive(p);
}

static ASTNode *parse_var_decl(Parser *p) {
    parser_advance(p);
    Token name = parser_consume(p, TOKEN_IDENT, "Expected variable name after 'let'");
    parser_consume(p, TOKEN_ASSIGN, "Expected '=' after variable name");
    ASTNode *init = parse_expr(p);
    parser_consume(p, TOKEN_SEMICOLON, "Expected ';' after variable declaration");
    return ast_new_var_decl(name.start, name.length, init);
}

static ASTNode *parse_return(Parser *p) {
    parser_advance(p);
    ASTNode *expr = parse_expr(p);
    parser_consume(p, TOKEN_SEMICOLON, "Expected ';' after return value");
    return ast_new_return(expr);
}

static ASTNode *parse_stmt(Parser *p) {
    if (p->current.type == TOKEN_LET) {
        return parse_var_decl(p);
    }
    if (p->current.type == TOKEN_RETURN) {
        return parse_return(p);
    }
    fprintf(stderr, "Syntax Error [Line %d]: Unexpected statement start\n", p->current.line);
    exit(EXIT_FAILURE);
}

static ASTNode *parse_block(Parser *p) {
    parser_consume(p, TOKEN_LBRACE, "Expected '{'");
    ASTNode *block = ast_new_block();

    while (p->current.type != TOKEN_RBRACE && p->current.type != TOKEN_EOF) {
        ASTNode *stmt = parse_stmt(p);
        ast_block_add_stmt(block, stmt);
    }

    parser_consume(p, TOKEN_RBRACE, "Expected '}'");
    return block;
}

ASTNode *parse_function(Parser *p) {
    parser_consume(p, TOKEN_DEF, "Expected 'def'");
    Token fn_name = parser_consume(p, TOKEN_IDENT, "Expected function name");
    parser_consume(p, TOKEN_LPAREN, "Expected '('");
    parser_consume(p, TOKEN_RPAREN, "Expected ')'");

    ASTNode *body = parse_block(p);
    return ast_new_fn_decl(fn_name.start, fn_name.length, body);
}

ASTNode *parse_program(Lexer *lex) {
    Parser p;
    p.lexer = lex;
    parser_advance(&p);
    return parse_function(&p);
}