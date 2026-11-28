#ifndef AST_H_
#define AST_H_

#include "token.h"

typedef enum {
    AST_INT_LIT,  // Integer literal
    AST_IDENT,    // Identifier literal
    AST_BINARY,   // binary operators 

    AST_VAR_DECL, // variable declaration
    AST_RETURN,   // return 
    AST_BLOCK,    // block

    AST_FN_DECL   // function declaration
} ASTNodeType;

typedef struct ASTNode ASTNode;

struct ASTNode {
    ASTNodeType type;

    union {
        struct {
            long int_value;
        } lit;

        struct {
            char name[64];
        } ident;

        struct {
            TokenType op;
            ASTNode *left;
            ASTNode *right;
        } binary;

        struct {
            char name[64];
            ASTNode *init_expr;
        } var_decl;

        struct {
            ASTNode *expr;
        } return_stmt;

        struct {
            ASTNode **statements;
            int count;
            int capacity;
        } block;

        struct {
            char name[64];
            ASTNode *body;
        } fn_decl;
    };
};



#endif