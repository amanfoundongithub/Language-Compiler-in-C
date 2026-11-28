#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser.h"

static void parser_advance(Parser* p) {
    p->current = lexer_next_token(p->lexer);
}

static Token parser_consume(Parser* p, TokenType type, const char* msg) {
    if (p->current.type != type) {
        PRINT_SYNTAX_ERROR_MESSAGE(p->current.line, msg, p->current.type);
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

    if (p->current.type == TOKEN_INT) {
        long val = strtol(p->current.start, NULL, 10);
        parser_advance(p);
        return ast_new_int(val);
    }

    if (p->current.type == TOKEN_IDENT) {
        Token id = p->current;
        parser_advance(p);
        if (p->current.type == TOKEN_LPAREN) {
            parser_advance(p); 
            ASTNode *call = ast_new_call(id.start, id.length);
            if (p->current.type != TOKEN_RPAREN) {
                while (1) {
                    ASTNode *arg = parse_expr(p);
                    ast_call_add_arg(call, arg);
                    if (p->current.type == TOKEN_COMMA) {
                        parser_advance(p); 
                    } else {
                        break;
                    }
                }
            }
            parser_consume(p, TOKEN_RPAREN, "Expected ')' after function arguments");
            return call;
        }
        return ast_new_ident(id.start, id.length);
    }

    if (p->current.type == TOKEN_LPAREN) {
        parser_advance(p);
        ASTNode* expr = parse_expr(p);
        parser_consume(p, TOKEN_RPAREN, "Expected ')' after expression");
        return expr;
    }

    PRINT_EXPRESSION_EXPECTED_MESSAGE(p->current.line);
    exit(EXIT_FAILURE);
}

static ASTNode* parse_multiplicative(Parser* p) {
    ASTNode* left = parse_primary(p);
    while (p->current.type == TOKEN_STAR || p->current.type == TOKEN_SLASH) {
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

static ASTNode* parse_relational(Parser* p) {
    ASTNode *left = parse_additive(p);
    while (p->current.type == TOKEN_EQ  || p->current.type == TOKEN_NEQ ||
           p->current.type == TOKEN_LT  || p->current.type == TOKEN_GT) {
        TokenType op = p->current.type;
        parser_advance(p);
        ASTNode *right = parse_additive(p);
        left = ast_new_binary(op, left, right);
    }
    return left;
}

static ASTNode *parse_print(Parser *p) {
    parser_advance(p);
    parser_consume(p, TOKEN_LPAREN, "Expected '(' after 'print'");
    ASTNode *expr = parse_expr(p);
    parser_consume(p, TOKEN_RPAREN, "Expected ')' after print expression");
    parser_consume(p, TOKEN_SEMICOLON, "Expected ';' after print statement");
    return ast_new_print(expr);
}

static ASTNode *parse_expr(Parser *p) {
    return parse_relational(p);
}

static ASTNode *parse_var_decl(Parser *p) {
    parser_advance(p);
    Token name = parser_consume(p, TOKEN_IDENT, "Expected variable name after 'let'");
    parser_consume(p, TOKEN_ASSIGN, "Expected '=' after variable name");
    ASTNode *init = parse_expr(p);
    parser_consume(p, TOKEN_SEMICOLON, "Expected ';' after variable declaration");
    return ast_new_var_decl(name.start, name.length, init);
}

static ASTNode *parse_assign_or_expr_stmt(Parser *p) {
    Token name = parser_consume(p, TOKEN_IDENT, "Expected identifier");
    if (p->current.type == TOKEN_ASSIGN) {
        parser_advance(p);
        ASTNode *expr = parse_expr(p);
        parser_consume(p, TOKEN_SEMICOLON, "Expected ';' after assignment");
        return ast_new_assign(name.start, name.length, expr);
    }
    PRINT_ASSIGNMENT_ERROR_MESSAGE(name.line, name.length, name.start);
    exit(EXIT_FAILURE);
}

static ASTNode *parse_return(Parser *p) {
    parser_advance(p);
    ASTNode *expr = parse_expr(p);
    parser_consume(p, TOKEN_SEMICOLON, "Expected ';' after return value");
    return ast_new_return(expr);
}

static ASTNode *parse_if(Parser *p) {
    parser_advance(p); 
    parser_consume(p, TOKEN_LPAREN, "Expected '(' after 'if'");
    ASTNode *cond = parse_expr(p);
    parser_consume(p, TOKEN_RPAREN, "Expected ')' after condition");
    ASTNode *then_branch = parse_block(p);
    ASTNode *else_branch = NULL;
    if (p->current.type == TOKEN_ELSE) {
        parser_advance(p); 
        if (p->current.type == TOKEN_IF) {
            else_branch = parse_if(p);
        } else {
            else_branch = parse_block(p);
        }
    }
    return ast_new_if(cond, then_branch, else_branch);
}

static ASTNode *parse_while(Parser *p) {
    parser_advance(p);
    parser_consume(p, TOKEN_LPAREN, "Expected '(' after 'while'");
    ASTNode *cond = parse_expr(p);
    parser_consume(p, TOKEN_RPAREN, "Expected ')' after condition");
    ASTNode *body = parse_block(p);
    return ast_new_while(cond, body);
}

static ASTNode *parse_stmt(Parser *p) {
    if (p->current.type == TOKEN_LET) {
        return parse_var_decl(p);
    }
    if (p->current.type == TOKEN_IDENT) {
        return parse_assign_or_expr_stmt(p);
    }
    if (p->current.type == TOKEN_RETURN) {
        return parse_return(p);
    }
    if (p->current.type == TOKEN_IF) {
        return parse_if(p);
    }
    if (p->current.type == TOKEN_WHILE) {
        return parse_while(p);
    }
    if (p->current.type == TOKEN_PRINT) {
        return parse_print(p);
    }
    PRINT_UNEXPECTED_STATEMENT_MESSAGE(p->current.line, p->current.type);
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

static ASTNode *parse_function(Parser *p) {
    parser_consume(p, TOKEN_DEF, "Expected 'def'");
    Token fn_name = parser_consume(p, TOKEN_IDENT, "Expected function name");
    parser_consume(p, TOKEN_LPAREN, "Expected '('");
    ASTNode *fn = ast_new_fn_decl(fn_name.start, fn_name.length, NULL);
    if (p->current.type != TOKEN_RPAREN) {
        while (1) {
            Token param = parser_consume(p, TOKEN_IDENT, "Expected parameter identifier");
            ast_fn_add_param(fn, param.start, param.length);
            if (p->current.type == TOKEN_COMMA) {
                parser_advance(p);
            } else {
                break;
            }
        }
    }
    parser_consume(p, TOKEN_RPAREN, "Expected ')' after parameter list");
    ASTNode *body = parse_block(p);
    fn->fn_decl.body = body;
    return fn;
}

ASTNode *parse_program(Lexer *lex) {
    Parser p;
    p.lexer = lex;
    parser_advance(&p);
    ASTNode *prog = ast_new_program();
    while (p.current.type != TOKEN_EOF) {
        ASTNode *fn = parse_function(&p);
        ast_program_add_fn(prog, fn);
    }
    return prog;
}