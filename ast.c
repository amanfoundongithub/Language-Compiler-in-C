#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

static ASTNode* alloc_node(ASTNodeType type) {
    ASTNode* node =  (ASTNode*) calloc(1, sizeof(ASTNode));
    if(!node) {
        fprintf(stderr, "Fatal error encountered during allocation: Out of Memory!!! Aborting.");
        exit(EXIT_FAILURE);
    }
    node->type = type;
    return node;
}

void add_trimmed_str(const char* src, int length, char* dest) {
    int len = length < MAX_LENGTH_OF_VARIABLE ? length : MAX_LENGTH_OF_VARIABLE;
    strncpy(dest, src, len);
    dest[len] = '\0';
}

ASTNode *ast_new_int(long value) {
    ASTNode* node = alloc_node(AST_INT_LIT);
    node->lit.int_value = value;
    return node;
}

ASTNode *ast_new_ident(const char *start, int length) {
    ASTNode* node = alloc_node(AST_IDENT);
    add_trimmed_str(start, length, node->ident.name);
    return node;
}

ASTNode *ast_new_binary(TokenType op, ASTNode *left, ASTNode *right) {
    ASTNode* node = alloc_node(AST_BINARY);
    node->binary.op = op;
    node->binary.left = left;
    node->binary.right = right;
    return node;
}

ASTNode *ast_new_var_decl(const char *name, int name_len, ASTNode *init_expr) {
    ASTNode* node = alloc_node(AST_VAR_DECL);
    node->var_decl.init_expr = init_expr;
    add_trimmed_str(name, name_len, node->var_decl.name);
    return node;
}

ASTNode *ast_new_return(ASTNode *expr) {
    ASTNode *n = alloc_node(AST_RETURN);
    n->return_stmt.expr = expr;
    return n;
}

ASTNode *ast_new_block(void) {
    ASTNode *n = alloc_node(AST_BLOCK);
    n->block.capacity = 8;
    n->block.count = 0;
    n->block.statements = (ASTNode **)malloc(sizeof(ASTNode *) * n->block.capacity);
    return n;
}

ASTNode *ast_new_fn_decl(const char *name, int name_len, ASTNode *body) {
    ASTNode *n = alloc_node(AST_FN_DECL);
    n->fn_decl.body = body;
    add_trimmed_str(name, name_len, n->fn_decl.name);
    return n;
}

void ast_block_add_stmt(ASTNode *block, ASTNode *stmt) {
    if (block->block.count >= block->block.capacity) {
        block->block.capacity *= 2;
        block->block.statements = (ASTNode **)realloc(block->block.statements,
                                  sizeof(ASTNode *) * block->block.capacity);
    }
    block->block.statements[block->block.count++] = stmt;
}

void ast_print(ASTNode *node, int indent) {
    if (!node) return;
    for (int i = 0; i < indent; i++) printf("  ");

    switch (node->type) {
        case AST_INT_LIT:
            printf("IntegerLiteral: %ld\n", node->lit.int_value);
            break;
        case AST_IDENT:
            printf("Identifier: %s\n", node->ident.name);
            break;
        case AST_BINARY:
            printf("BinaryOp (%s):\n", 
                   node->binary.op == TOKEN_PLUS ? "+" :
                   node->binary.op == TOKEN_MINUS ? "-" :
                   node->binary.op == TOKEN_STAR ? "*" : "/");
            ast_print(node->binary.left, indent + 1);
            ast_print(node->binary.right, indent + 1);
            break;
        case AST_VAR_DECL:
            printf("VarDecl (let %s =):\n", node->var_decl.name);
            ast_print(node->var_decl.init_expr, indent + 1);
            break;
        case AST_RETURN:
            printf("ReturnStatement:\n");
            ast_print(node->return_stmt.expr, indent + 1);
            break;
        case AST_BLOCK:
            printf("Block (%d statements):\n", node->block.count);
            for (int i = 0; i < node->block.count; i++) {
                ast_print(node->block.statements[i], indent + 1);
            }
            break;
        case AST_FN_DECL:
            printf("FunctionDecl: def %s()\n", node->fn_decl.name);
            ast_print(node->fn_decl.body, indent + 1);
            break;
    }
}