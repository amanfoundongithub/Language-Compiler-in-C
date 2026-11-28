#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

static ASTNode* alloc_node(ASTNodeType type) {
    ASTNode* node =  (ASTNode*) calloc(1, sizeof(ASTNode));
    if(!node) {
        fprintf(stderr, "Fatal error encountered during allocaiton: Out of Memory!!! Aborting.");
        exit(EXIT_FAILURE);
    }
    node->type = type;
    return node;
}

ASTNode *ast_new_int(long value) {
    ASTNode* node = alloc_node(AST_INT_LIT);
    node->lit.int_value = value;
    return node;
}

ASTNode *ast_new_ident(const char *start, int length) {
    ASTNode* node = alloc_node(AST_IDENT);
    int len = length < 63? length : 63;
    strncpy(node->ident.name, start, len);
    node->ident.name[len] = '\0';
    return node;
}

ASTNode *ast_new_binary(TokenType op, ASTNode *left, ASTNode *right) {
    ASTNode* node = alloc_node(AST_BINARY);
    node->binary.op = op;
    node->binary.left = left;
    node->binary.right = right;
    return node;
}