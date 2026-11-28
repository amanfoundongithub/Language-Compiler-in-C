#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "codegen.h"

static TargetArch resolve_target(TargetArch target) {
    if(target != TARGET_AUTO) {
        return target;
    }

#if defined(__APPLE__) && defined(__aarch64__)
    return TARGET_ARM64_MACOS;
#elif defined(__APPLE__) && (defined(__x86_64__) || defined(_M_X64))
    return TARGET_X86_MACOS;
#else
    return TARGET_X86_LINUX;
#endif
}

const char *target_name(TargetArch target) {
    switch (resolve_target(target)) {
        case TARGET_ARM64_MACOS: return "macOS ARM64 (Apple Silicon)";
        case TARGET_X86_MACOS:   return "macOS x86-64 (Intel / Rosetta)";
        case TARGET_X86_LINUX:   return "Linux x86-64";
        default:                 return "Unknown";
    }
}

/* --- Common Symbol Table for Local Variables --- */
typedef struct {
    char name[64];
    int stack_offset; // Byte offset from base/frame pointer
} LocalVar;

typedef struct {
    LocalVar locals[64];
    int count;
    int current_offset;
} SymbolTable;

static SymbolTable symtab;

static void symtab_init(void) {
    symtab.count = 0;
    symtab.current_offset = 0;
}

static void symtab_add(const char *name) {
    if (symtab.count >= 64) {
        fprintf(stderr, "Error: Maximum local variables (64) exceeded\n");
        exit(1);
    }
    symtab.current_offset += 8; // 8 bytes per 64-bit int
    strncpy(symtab.locals[symtab.count].name, name, 63);
    symtab.locals[symtab.count].name[63] = '\0';
    symtab.locals[symtab.count].stack_offset = symtab.current_offset;
    symtab.count++;
}

static int symtab_lookup(const char *name) {
    for (int i = 0; i < symtab.count; i++) {
        if (strcmp(symtab.locals[i].name, name) == 0) {
            return symtab.locals[i].stack_offset;
        }
    }
    fprintf(stderr, "Semantic Error: Variable '%s' used before definition\n", name);
    exit(1);
}

/* ========================================================================= */
/*                              x86-64 BACKEND                               */
/* ========================================================================= */

static void gen_x86_expr(ASTNode *node) {
    if (!node) return;

    switch (node->type) {
        case AST_INT_LIT:
            printf("  push %ld\n", node->lit.int_value);
            break;

        case AST_IDENT: {
            int offset = symtab_lookup(node->ident.name);
            printf("  mov rax, [rbp - %d]\n", offset);
            printf("  push rax\n");
            break;
        }

        case AST_BINARY:
            gen_x86_expr(node->binary.left);
            gen_x86_expr(node->binary.right);

            printf("  pop rdi\n"); // Right operand
            printf("  pop rax\n"); // Left operand

            switch (node->binary.op) {
                case TOKEN_PLUS:  printf("  add rax, rdi\n"); break;
                case TOKEN_MINUS: printf("  sub rax, rdi\n"); break;
                case TOKEN_STAR:  printf("  imul rax, rdi\n"); break;
                case TOKEN_SLASH:
                    printf("  cqo\n");
                    printf("  idiv rdi\n");
                    break;
                default:
                    fprintf(stderr, "Unsupported operator in x86 codegen\n");
                    exit(1);
            }
            printf("  push rax\n");
            break;

        default:
            break;
    }
}

static void gen_x86_stmt(ASTNode *node) {
    if (!node) return;

    switch (node->type) {
        case AST_VAR_DECL:
            gen_x86_expr(node->var_decl.init_expr);
            symtab_add(node->var_decl.name);
            int offset = symtab_lookup(node->var_decl.name);
            printf("  pop rax\n");
            printf("  mov [rbp - %d], rax\n", offset);
            break;

        case AST_RETURN:
            gen_x86_expr(node->return_stmt.expr);
            printf("  pop rax\n");
            printf("  mov rsp, rbp\n");
            printf("  pop rbp\n");
            printf("  ret\n");
            break;

        case AST_BLOCK:
            for (int i = 0; i < node->block.count; i++) {
                gen_x86_stmt(node->block.statements[i]);
            }
            break;

        default:
            break;
    }
}

static void gen_x86(ASTNode *root, int is_macos) {
    const char *prefix = is_macos ? "_" : "";

    printf(".intel_syntax noprefix\n");
    printf(".globl %s%s\n", prefix, root->fn_decl.name);
    printf("%s%s:\n", prefix, root->fn_decl.name);

    // Frame setup (16-byte stack aligned)
    printf("  push rbp\n");
    printf("  mov rbp, rsp\n");
    printf("  sub rsp, 256\n");

    gen_x86_stmt(root->fn_decl.body);

    // Default epilogue fallback
    printf("  mov rsp, rbp\n");
    printf("  pop rbp\n");
    printf("  ret\n");
}

/* ========================================================================= */
/*                              ARM64 BACKEND                                */
/* ========================================================================= */

// Stack discipline for ARM64:
// - Push x0 to stack:  str x0, [sp, -16]!
// - Pop stack to reg:   ldr <reg>, [sp], 16
static void gen_arm64_expr(ASTNode *node) {
    if (!node) return;

    switch (node->type) {
        case AST_INT_LIT:
            printf("  mov x0, #%ld\n", node->lit.int_value);
            printf("  str x0, [sp, -16]!\n");
            break;

        case AST_IDENT: {
            int offset = symtab_lookup(node->ident.name);
            printf("  ldr x0, [fp, #-%d]\n", offset);
            printf("  str x0, [sp, -16]!\n");
            break;
        }

        case AST_BINARY:
            gen_arm64_expr(node->binary.left);
            gen_arm64_expr(node->binary.right);

            printf("  ldr x1, [sp], 16\n"); // Pop right operand
            printf("  ldr x0, [sp], 16\n"); // Pop left operand

            switch (node->binary.op) {
                case TOKEN_PLUS:  printf("  add x0, x0, x1\n"); break;
                case TOKEN_MINUS: printf("  sub x0, x0, x1\n"); break;
                case TOKEN_STAR:  printf("  mul x0, x0, x1\n"); break;
                case TOKEN_SLASH: printf("  sdiv x0, x0, x1\n"); break;
                default:
                    fprintf(stderr, "Unsupported operator in ARM64 codegen\n");
                    exit(1);
            }
            printf("  str x0, [sp, -16]!\n");
            break;

        default:
            break;
    }
}

static void gen_arm64_stmt(ASTNode *node) {
    if (!node) return;

    switch (node->type) {
        case AST_VAR_DECL:
            gen_arm64_expr(node->var_decl.init_expr);
            symtab_add(node->var_decl.name);
            int offset = symtab_lookup(node->var_decl.name);
            printf("  ldr x0, [sp], 16\n");
            printf("  str x0, [fp, #-%d]\n", offset);
            break;

        case AST_RETURN:
            gen_arm64_expr(node->return_stmt.expr);
            printf("  ldr x0, [sp], 16\n"); // Return value belongs in x0
            printf("  mov sp, fp\n");
            printf("  ldp fp, lr, [sp], 16\n");
            printf("  ret\n");
            break;

        case AST_BLOCK:
            for (int i = 0; i < node->block.count; i++) {
                gen_arm64_stmt(node->block.statements[i]);
            }
            break;

        default:
            break;
    }
}

static void gen_arm64(ASTNode *root) {
    // macOS Mach-O symbol prefix '_'
    printf(".globl _%s\n", root->fn_decl.name);
    printf(".p2align 2\n");
    printf("_%s:\n", root->fn_decl.name);

    // Save frame pointer (x29/fp) and link register (x30/lr)
    printf("  stp fp, lr, [sp, -16]!\n");
    printf("  mov fp, sp\n");
    printf("  sub sp, sp, #256\n");

    gen_arm64_stmt(root->fn_decl.body);

    // Default epilogue fallback
    printf("  sub sp, fp, #16\n");
    printf("  ldp fp, lr, [sp], 16\n");
    printf("  ret\n");
}

/* ========================================================================= */
/*                          DISPATCHER ENTRY POINT                           */
/* ========================================================================= */

void gen_program(ASTNode *root, TargetArch target) {
    if (!root || root->type != AST_FN_DECL) {
        fprintf(stderr, "Codegen Error: Root node must be a function declaration\n");
        exit(1);
    }

    symtab_init();
    TargetArch resolved = resolve_target(target);

    // Informational comment at the head of the emitted assembly
    printf("// Target Architecture: %s\n", target_name(resolved));

    switch (resolved) {
        case TARGET_ARM64_MACOS:
            gen_arm64(root);
            break;
        case TARGET_X86_MACOS:
            gen_x86(root, 1);
            break;
        case TARGET_X86_LINUX:
            gen_x86(root, 0);
            break;
        default:
            fprintf(stderr, "Unknown target architecture\n");
            exit(1);
    }
}