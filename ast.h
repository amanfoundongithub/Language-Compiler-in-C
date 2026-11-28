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
    
    AST_IF,       // Conditional if block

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

        struct {
            ASTNode *cond;
            ASTNode *then_branch;
            ASTNode *else_branch;
        } if_stmt;
    };
};

#define MAX_LENGTH_OF_VARIABLE 63

// Init AST Node based on the values we are getting
ASTNode *ast_new_int(long value);
ASTNode *ast_new_ident(const char *start, int length);
ASTNode *ast_new_binary(TokenType op, ASTNode *left, ASTNode *right);
ASTNode *ast_new_var_decl(const char *name, int name_len, ASTNode *init_expr);
ASTNode *ast_new_return(ASTNode *expr);
ASTNode *ast_new_if(ASTNode *cond, ASTNode *then_branch, ASTNode *else_branch);
ASTNode *ast_new_block(void);
ASTNode *ast_new_fn_decl(const char *name, int name_len, ASTNode *body);

// Add statement
void ast_block_add_stmt(ASTNode *block, ASTNode *stmt);

// Debug function; will be removed in future
void ast_print(ASTNode *node, int indent);


#endif