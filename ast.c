#include <stdio.h>
#include <stdlib.h>
#include "ast.h"
#include "utils.h"

static ASTNode *alloc_node(ASTNodeType type) {
    ASTNode *node = (ASTNode *)calloc(1, sizeof(ASTNode));
    if (!node) {
        fprintf(stderr, OUT_OF_MEMORY_EXCEPTION_MESSAGE("AST Node Allocation"));
        exit(EXIT_FAILURE);
    }
    node->type = type;
    return node;
}

ASTNode *ast_new_program(void) {
    ASTNode *n = alloc_node(AST_PROGRAM);
    n->program.capacity = MAX_PARAMS_OF_FUNC;
    n->program.count = 0;
    n->program.functions = (ASTNode **)malloc(sizeof(ASTNode *) * n->program.capacity);
    return n;
}

void ast_program_add_fn(ASTNode *prog, ASTNode *fn) {
    if (prog->program.count >= prog->program.capacity) {
        prog->program.capacity *= 2;
        prog->program.functions = (ASTNode **)realloc(prog->program.functions, sizeof(ASTNode *) * prog->program.capacity);
    }
    prog->program.functions[prog->program.count++] = fn;
}

ASTNode *ast_new_fn_decl(const char *name, int name_len, ASTNode *body) {
    ASTNode *n = alloc_node(AST_FN_DECL);
    set_dst_as_trimmed_src(name, n->fn_decl.name, name_len, MAX_SIZE_OF_VAR);
    n->fn_decl.param_count = 0;
    n->fn_decl.body = body;
    return n;
}

void ast_fn_add_param(ASTNode *fn, const char *name, int name_len) {
    if (fn->fn_decl.param_count >= MAX_PARAMS_OF_FUNC) {
        fprintf(stderr, MAX_VARIABLES_EXCEEDED_EXCEPTION_MESSAGE);
        exit(EXIT_FAILURE);
    }
    set_dst_as_trimmed_src(name, fn->fn_decl.params[fn->fn_decl.param_count], name_len, MAX_SIZE_OF_VAR);
    fn->fn_decl.param_count++;
}

ASTNode *ast_new_call(const char *name, int name_len) {
    ASTNode *n = alloc_node(AST_CALL);
    set_dst_as_trimmed_src(name, n->call.name, name_len, MAX_SIZE_OF_VAR);
    n->call.arg_count = 0;
    return n;
}

void ast_call_add_arg(ASTNode *call, ASTNode *arg) {
    if (call->call.arg_count >= MAX_PARAMS_OF_FUNC) {
        fprintf(stderr, MAX_VARIABLES_EXCEEDED_EXCEPTION_MESSAGE);
        exit(EXIT_FAILURE);
    }
    call->call.args[call->call.arg_count++] = arg;
}

ASTNode *ast_new_int(long value) {
    ASTNode *n = alloc_node(AST_INT_LIT);
    n->lit.int_value = value;
    return n;
}

ASTNode *ast_new_ident(const char *start, int length) {
    ASTNode *n = alloc_node(AST_IDENT);
    set_dst_as_trimmed_src(start, n->ident.name, length, MAX_SIZE_OF_VAR);
    return n;
}

ASTNode *ast_new_binary(TokenType op, ASTNode *left, ASTNode *right) {
    ASTNode *n = alloc_node(AST_BINARY);
    n->binary.op = op;
    n->binary.left = left;
    n->binary.right = right;
    return n;
}

ASTNode *ast_new_var_decl(const char *name, int name_len, ASTNode *init_expr) {
    ASTNode *n = alloc_node(AST_VAR_DECL);
    set_dst_as_trimmed_src(name, n->var_decl.name, name_len, MAX_SIZE_OF_VAR);
    n->var_decl.init_expr = init_expr;
    return n;
}

ASTNode *ast_new_assign(const char *name, int name_len, ASTNode *expr) {
    ASTNode *n = alloc_node(AST_ASSIGN);
    set_dst_as_trimmed_src(name, n->assign_stmt.name, name_len, MAX_SIZE_OF_VAR);
    n->assign_stmt.expr = expr;
    return n;
}

ASTNode *ast_new_return(ASTNode *expr) {
    ASTNode *n = alloc_node(AST_RETURN);
    n->return_stmt.expr = expr;
    return n;
}

ASTNode *ast_new_if(ASTNode *cond, ASTNode *then_branch, ASTNode *else_branch) {
    ASTNode *n = alloc_node(AST_IF);
    n->if_stmt.cond = cond;
    n->if_stmt.then_branch = then_branch;
    n->if_stmt.else_branch = else_branch;
    return n;
}

ASTNode *ast_new_while(ASTNode *cond, ASTNode *body) {
    ASTNode *n = alloc_node(AST_WHILE);
    n->while_stmt.cond = cond;
    n->while_stmt.body = body;
    return n;
}

ASTNode *ast_new_block(void) {
    ASTNode *n = alloc_node(AST_BLOCK);
    n->block.capacity = MAX_PARAMS_OF_FUNC;
    n->block.count = 0;
    n->block.statements = (ASTNode **)malloc(sizeof(ASTNode *) * n->block.capacity);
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

ASTNode *ast_new_print(ASTNode *expr) {
    ASTNode *n = alloc_node(AST_PRINT);
    n->print_stmt.expr = expr;
    return n;
}

static const char *op_to_str(TokenType op) {
    switch (op) {
        case TOKEN_PLUS:  return "+";
        case TOKEN_MINUS: return "-";
        case TOKEN_STAR:  return "*";
        case TOKEN_SLASH: return "/";
        case TOKEN_EQ:    return "==";
        case TOKEN_NEQ:   return "!=";
        case TOKEN_LT:    return "<";
        case TOKEN_GT:    return ">";
        default:          return "?";
    }
}

void ast_print(ASTNode *node, int indent) {
    if (!node) return;
    for (int i = 0; i < indent; i++) printf("  ");

    switch (node->type) {
        case AST_PROGRAM:
            printf("Program (%d functions):\n", node->program.count);
            for (int i = 0; i < node->program.count; i++) {
                ast_print(node->program.functions[i], indent + 1);
            }
            break;
        case AST_FN_DECL:
            printf("FunctionDecl: def %s(", node->fn_decl.name);
            for (int i = 0; i < node->fn_decl.param_count; i++) {
                printf("%s%s", node->fn_decl.params[i],
                       i + 1 < node->fn_decl.param_count ? ", " : "");
            }
            printf(")\n");
            ast_print(node->fn_decl.body, indent + 1);
            break;
        case AST_CALL:
            printf("CallExpr: %s() [%d args]\n", node->call.name, node->call.arg_count);
            for (int i = 0; i < node->call.arg_count; i++) {
                ast_print(node->call.args[i], indent + 1);
            }
            break;
        case AST_INT_LIT:
            printf("IntegerLiteral: %ld\n", node->lit.int_value);
            break;
        case AST_IDENT:
            printf("Identifier: %s\n", node->ident.name);
            break;
        case AST_BINARY:
            printf("BinaryOp (%s):\n", op_to_str(node->binary.op));
            ast_print(node->binary.left, indent + 1);
            ast_print(node->binary.right, indent + 1);
            break;
        case AST_VAR_DECL:
            printf("VarDecl (let %s =):\n", node->var_decl.name);
            ast_print(node->var_decl.init_expr, indent + 1);
            break;
        case AST_ASSIGN:
            printf("Assignment (%s =):\n", node->assign_stmt.name);
            ast_print(node->assign_stmt.expr, indent + 1);
            break;
        case AST_RETURN:
            printf("ReturnStatement:\n");
            ast_print(node->return_stmt.expr, indent + 1);
            break;
        case AST_IF:
            printf("IfStatement:\n");
            for (int i = 0; i < indent + 1; i++) printf("  ");
            printf(".Condition:\n");
            ast_print(node->if_stmt.cond, indent + 2);
            for (int i = 0; i < indent + 1; i++) printf("  ");
            printf(".Then:\n");
            ast_print(node->if_stmt.then_branch, indent + 2);
            if (node->if_stmt.else_branch) {
                for (int i = 0; i < indent + 1; i++) printf("  ");
                printf(".Else:\n");
                ast_print(node->if_stmt.else_branch, indent + 2);
            }
            break;
        case AST_WHILE:
            printf("WhileStatement:\n");
            for (int i = 0; i < indent + 1; i++) printf("  ");
            printf(".Condition:\n");
            ast_print(node->while_stmt.cond, indent + 2);
            for (int i = 0; i < indent + 1; i++) printf("  ");
            printf(".Body:\n");
            ast_print(node->while_stmt.body, indent + 2);
            break;
        case AST_BLOCK:
            printf("Block (%d statements):\n", node->block.count);
            for (int i = 0; i < node->block.count; i++) {
                ast_print(node->block.statements[i], indent + 1);
            }
            break;
        case AST_PRINT:
            printf("PrintStatement:\n");
            ast_print(node->print_stmt.expr, indent + 1);
            break;
    }
}