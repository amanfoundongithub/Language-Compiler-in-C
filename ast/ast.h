/**
 * Header declaration for an Abstract Syntax Tree (AST), a tree
 * that is produced when the lexer parses each token and send them 
 * to parsing, allowing to use our syntatic grammar and operating rules.
 * 
 * This file declares the nodes and helper function to make these nodes
 * and manipulate them.
 * 
 * @version 1.2.1
 * @author amanfoundongithub
 * 
 */
#ifndef AST_H_
#define AST_H_

#include "../token/token.h"
#include "../utils/constants.h"

typedef enum {
    // Top-Level
    AST_PROGRAM,       // Program node as a root node.
    AST_FN_DECL,       // Invidual function declaration.

    // Statements
    AST_VAR_DECL,      // let x = <expr>;
    AST_ASSIGN,        // x = <expr>;
    AST_RETURN,        // return <expr>;
    AST_IF,            // if (<cond>) <then> else <else>
    AST_WHILE,         // while (<cond>) <body>
    AST_BLOCK,         // { stmt1; stmt2; }
    AST_PRINT,         // print(x);

    // Expressions
    AST_INT_LIT,       // 5, 42
    AST_IDENT,         // x, y
    AST_BINARY,        // left + right, left == right, etc.
    AST_CALL           // foo(arg1, arg2)
} ASTNodeType;

typedef struct ASTNode ASTNode;

struct ASTNode {
    ASTNodeType type;

    union {

        struct {
            ASTNode **functions;
            int count;
            int capacity;
        } program;

        struct {
            char name[MAX_SIZE_OF_VAR_LIT];
            char params[MAX_PARAMS_OF_FUNC][MAX_SIZE_OF_VAR_LIT]; 
            int param_count;
            ASTNode *body;
        } fn_decl;

        struct {
            long int_value;
        } lit;

        struct {
            char name[MAX_SIZE_OF_VAR_LIT];
        } ident;

        struct {
            TokenType op;
            ASTNode *left;
            ASTNode *right;
        } binary;

        struct {
            char name[MAX_SIZE_OF_VAR_LIT];
            ASTNode *args[MAX_PARAMS_OF_FUNC];
            int arg_count;
        } call;

        struct {
            char name[MAX_SIZE_OF_VAR_LIT];
            ASTNode *init_expr;
        } var_decl;

        struct {
            char name[MAX_SIZE_OF_VAR_LIT];
            ASTNode *expr;
        } assign_stmt;

        struct {
            ASTNode *expr;
        } return_stmt;

        struct {
            ASTNode *cond;
            ASTNode *then_branch;
            ASTNode *else_branch;
        } if_stmt;

        struct {
            ASTNode *cond;
            ASTNode *body;
        } while_stmt;

        struct {
            ASTNode **statements;
            int count;
            int capacity;
        } block;

        struct {
            ASTNode *expr;
        } print_stmt;
    };

};

// Top-level program widget construction
ASTNode *ast_new_program(void);
void ast_program_add_fn(ASTNode *prog, ASTNode *fn);

// Function management
ASTNode *ast_new_fn_decl(const char *name, int name_len, ASTNode *body);
void ast_fn_add_param(ASTNode *fn, const char *name, int name_len);

// Call management
ASTNode *ast_new_call(const char *name, int name_len);
void ast_call_add_arg(ASTNode *call, ASTNode *arg);

// Individual nodes constructions declaration
ASTNode *ast_new_int(long value);
ASTNode *ast_new_ident(const char *start, int length);
ASTNode *ast_new_binary(TokenType op, ASTNode *left, ASTNode *right);
ASTNode *ast_new_var_decl(const char *name, int name_len, ASTNode *init_expr);
ASTNode *ast_new_assign(const char *name, int name_len, ASTNode *expr);
ASTNode *ast_new_return(ASTNode *expr);
ASTNode *ast_new_if(ASTNode *cond, ASTNode *then_branch, ASTNode *else_branch);
ASTNode *ast_new_while(ASTNode *cond, ASTNode *body);
ASTNode *ast_new_block(void);
ASTNode *ast_new_print(ASTNode *expr);

// Statement management utility
void ast_block_add_stmt(ASTNode *block, ASTNode *stmt);

// Debugging utility to print stack trace
void ast_print(ASTNode *node, int indent);

#endif