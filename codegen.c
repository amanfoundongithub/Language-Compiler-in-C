#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "codegen.h"

/* --- Target Resolution --- */
static TargetArch resolve_target(TargetArch target) {
    if (target != TARGET_AUTO) {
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

/* --- Label Generator for Control Flow --- */
static int label_counter = 0;
static int next_label(void) {
    return ++label_counter;
}

/* --- Symbol Table for Local Variables & Parameters --- */
typedef struct {
    char name[64];
    int stack_offset;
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

static const char *x86_arg_regs[] = {"rdi", "rsi", "rdx", "rcx", "r8", "r9"};

static void gen_x86_expr(ASTNode *node, int is_macos);
static void gen_x86_stmt(ASTNode *node, int is_macos);

static void gen_x86_expr(ASTNode *node, int is_macos) {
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

        case AST_CALL: {
            for (int i = 0; i < node->call.arg_count; i++) {
                gen_x86_expr(node->call.args[i], is_macos);
            }

            for (int i = node->call.arg_count - 1; i >= 0; i--) {
                printf("  pop %s\n", x86_arg_regs[i]);
            }

            const char *prefix = is_macos ? "_" : "";
            printf("  call %s%s\n", prefix, node->call.name);
            printf("  push rax\n");
            break;
        }

        case AST_BINARY:
            gen_x86_expr(node->binary.left, is_macos);
            gen_x86_expr(node->binary.right, is_macos);

            printf("  pop rdi\n");
            printf("  pop rax\n");

            switch (node->binary.op) {
                case TOKEN_PLUS:  printf("  add rax, rdi\n"); break;
                case TOKEN_MINUS: printf("  sub rax, rdi\n"); break;
                case TOKEN_STAR:  printf("  imul rax, rdi\n"); break;
                case TOKEN_SLASH:
                    printf("  cqo\n");
                    printf("  idiv rdi\n");
                    break;
                case TOKEN_EQ:
                    printf("  cmp rax, rdi\n");
                    printf("  sete al\n");
                    printf("  movzx rax, al\n");
                    break;
                case TOKEN_NEQ:
                    printf("  cmp rax, rdi\n");
                    printf("  setne al\n");
                    printf("  movzx rax, al\n");
                    break;
                case TOKEN_LT:
                    printf("  cmp rax, rdi\n");
                    printf("  setl al\n");
                    printf("  movzx rax, al\n");
                    break;
                case TOKEN_GT:
                    printf("  cmp rax, rdi\n");
                    printf("  setg al\n");
                    printf("  movzx rax, al\n");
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

static void gen_x86_stmt(ASTNode *node, int is_macos) {
    if (!node) return;

    switch (node->type) {
        case AST_VAR_DECL: {
            gen_x86_expr(node->var_decl.init_expr, is_macos);
            symtab_add(node->var_decl.name);
            int offset = symtab_lookup(node->var_decl.name);
            printf("  pop rax\n");
            printf("  mov [rbp - %d], rax\n", offset);
            break;
        }

        case AST_ASSIGN: {
            gen_x86_expr(node->assign_stmt.expr, is_macos);
            int offset = symtab_lookup(node->assign_stmt.name);
            printf("  pop rax\n");
            printf("  mov [rbp - %d], rax\n", offset);
            break;
        }

        case AST_PRINT: {
            gen_x86_expr(node->print_stmt.expr, is_macos);
            printf("  pop rsi\n");
            if (is_macos) {
                printf("  lea rdi, [rip + _fmt_int]\n");
                printf("  xor al, al\n");
                printf("  call _printf\n");
            } else {
                printf("  lea rdi, [rip + fmt_int]\n");
                printf("  xor al, al\n");
                printf("  call printf@PLT\n");
            }
            break;
        }

        case AST_RETURN:
            gen_x86_expr(node->return_stmt.expr, is_macos);
            printf("  pop rax\n");
            printf("  mov rsp, rbp\n");
            printf("  pop rbp\n");
            printf("  ret\n");
            break;

        case AST_IF: {
            int id = next_label();
            gen_x86_expr(node->if_stmt.cond, is_macos);
            printf("  pop rax\n");
            printf("  cmp rax, 0\n");

            if (node->if_stmt.else_branch) {
                printf("  je .L_else_%d\n", id);
                gen_x86_stmt(node->if_stmt.then_branch, is_macos);
                printf("  jmp .L_end_%d\n", id);
                printf(".L_else_%d:\n", id);
                gen_x86_stmt(node->if_stmt.else_branch, is_macos);
                printf(".L_end_%d:\n", id);
            } else {
                printf("  je .L_end_%d\n", id);
                gen_x86_stmt(node->if_stmt.then_branch, is_macos);
                printf(".L_end_%d:\n", id);
            }
            break;
        }

        case AST_WHILE: {
            int id = next_label();
            printf(".L_loop_start_%d:\n", id);
            gen_x86_expr(node->while_stmt.cond, is_macos);
            printf("  pop rax\n");
            printf("  cmp rax, 0\n");
            printf("  je .L_loop_end_%d\n", id);
            gen_x86_stmt(node->while_stmt.body, is_macos);
            printf("  jmp .L_loop_start_%d\n", id);
            printf(".L_loop_end_%d:\n", id);
            break;
        }

        case AST_BLOCK:
            for (int i = 0; i < node->block.count; i++) {
                gen_x86_stmt(node->block.statements[i], is_macos);
            }
            break;

        default:
            break;
    }
}

static void gen_x86_function(ASTNode *fn, int is_macos) {
    symtab_init();
    const char *prefix = is_macos ? "_" : "";

    printf("\n.globl %s%s\n", prefix, fn->fn_decl.name);
    printf("%s%s:\n", prefix, fn->fn_decl.name);

    printf("  push rbp\n");
    printf("  mov rbp, rsp\n");
    printf("  sub rsp, 256\n");

    for (int i = 0; i < fn->fn_decl.param_count; i++) {
        symtab_add(fn->fn_decl.params[i]);
        int offset = symtab_lookup(fn->fn_decl.params[i]);
        printf("  mov [rbp - %d], %s\n", offset, x86_arg_regs[i]);
    }

    gen_x86_stmt(fn->fn_decl.body, is_macos);

    printf("  mov rsp, rbp\n");
    printf("  pop rbp\n");
    printf("  ret\n");
}

/* ========================================================================= */
/*                              ARM64 BACKEND                                */
/* ========================================================================= */

static const char *arm64_arg_regs[] = {"x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"};

static void gen_arm64_expr(ASTNode *node);
static void gen_arm64_stmt(ASTNode *node);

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

        case AST_CALL: {
            for (int i = 0; i < node->call.arg_count; i++) {
                gen_arm64_expr(node->call.args[i]);
            }

            for (int i = node->call.arg_count - 1; i >= 0; i--) {
                printf("  ldr %s, [sp], 16\n", arm64_arg_regs[i]);
            }

            printf("  bl _%s\n", node->call.name);
            printf("  str x0, [sp, -16]!\n");
            break;
        }

        case AST_BINARY:
            gen_arm64_expr(node->binary.left);
            gen_arm64_expr(node->binary.right);

            printf("  ldr x1, [sp], 16\n");
            printf("  ldr x0, [sp], 16\n");

            switch (node->binary.op) {
                case TOKEN_PLUS:  printf("  add x0, x0, x1\n"); break;
                case TOKEN_MINUS: printf("  sub x0, x0, x1\n"); break;
                case TOKEN_STAR:  printf("  mul x0, x0, x1\n"); break;
                case TOKEN_SLASH: printf("  sdiv x0, x0, x1\n"); break;
                case TOKEN_EQ:
                    printf("  cmp x0, x1\n");
                    printf("  cset x0, eq\n");
                    break;
                case TOKEN_NEQ:
                    printf("  cmp x0, x1\n");
                    printf("  cset x0, ne\n");
                    break;
                case TOKEN_LT:
                    printf("  cmp x0, x1\n");
                    printf("  cset x0, lt\n");
                    break;
                case TOKEN_GT:
                    printf("  cmp x0, x1\n");
                    printf("  cset x0, gt\n");
                    break;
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
        case AST_VAR_DECL: {
            gen_arm64_expr(node->var_decl.init_expr);
            symtab_add(node->var_decl.name);
            int offset = symtab_lookup(node->var_decl.name);
            printf("  ldr x0, [sp], 16\n");
            printf("  str x0, [fp, #-%d]\n", offset);
            break;
        }

        case AST_ASSIGN: {
            gen_arm64_expr(node->assign_stmt.expr);
            int offset = symtab_lookup(node->assign_stmt.name);
            printf("  ldr x0, [sp], 16\n");
            printf("  str x0, [fp, #-%d]\n", offset);
            break;
        }

        case AST_PRINT: {
            gen_arm64_expr(node->print_stmt.expr);
            // 1. Pop expression value into x1
            printf("  ldr x1, [sp], 16\n");

            // 2. Load address of format string into x0
            printf("  adrp x0, _fmt_int@PAGE\n");
            printf("  add x0, x0, _fmt_int@PAGEOFF\n");

            // 3. Apple Silicon variadic parameter passing:
            // Store argument onto stack at [sp], maintaining 16-byte alignment
            printf("  str x1, [sp, -16]!\n");
            printf("  bl _printf\n");
            printf("  add sp, sp, 16\n");
            break;
        }

        case AST_RETURN:
            gen_arm64_expr(node->return_stmt.expr);
            printf("  ldr x0, [sp], 16\n");
            printf("  mov sp, fp\n");
            printf("  ldp fp, lr, [sp], 16\n");
            printf("  ret\n");
            break;

        case AST_IF: {
            int id = next_label();
            gen_arm64_expr(node->if_stmt.cond);
            printf("  ldr x0, [sp], 16\n");

            if (node->if_stmt.else_branch) {
                printf("  cbz x0, L_else_%d\n", id);
                gen_arm64_stmt(node->if_stmt.then_branch);
                printf("  b L_end_%d\n", id);
                printf("L_else_%d:\n", id);
                gen_arm64_stmt(node->if_stmt.else_branch);
                printf("L_end_%d:\n", id);
            } else {
                printf("  cbz x0, L_end_%d\n", id);
                gen_arm64_stmt(node->if_stmt.then_branch);
                printf("L_end_%d:\n", id);
            }
            break;
        }

        case AST_WHILE: {
            int id = next_label();
            printf("L_loop_start_%d:\n", id);
            gen_arm64_expr(node->while_stmt.cond);
            printf("  ldr x0, [sp], 16\n");
            printf("  cbz x0, L_loop_end_%d\n", id);
            gen_arm64_stmt(node->while_stmt.body);
            printf("  b L_loop_start_%d\n", id);
            printf("L_loop_end_%d:\n", id);
            break;
        }

        case AST_BLOCK:
            for (int i = 0; i < node->block.count; i++) {
                gen_arm64_stmt(node->block.statements[i]);
            }
            break;

        default:
            break;
    }
}

static void gen_arm64_function(ASTNode *fn) {
    symtab_init();

    printf("\n.globl _%s\n", fn->fn_decl.name);
    printf(".p2align 2\n");
    printf("_%s:\n", fn->fn_decl.name);

    printf("  stp fp, lr, [sp, -16]!\n");
    printf("  mov fp, sp\n");
    printf("  sub sp, sp, #256\n");

    for (int i = 0; i < fn->fn_decl.param_count; i++) {
        symtab_add(fn->fn_decl.params[i]);
        int offset = symtab_lookup(fn->fn_decl.params[i]);
        printf("  str %s, [fp, #-%d]\n", arm64_arg_regs[i], offset);
    }

    gen_arm64_stmt(fn->fn_decl.body);

    printf("  mov sp, fp\n");
    printf("  ldp fp, lr, [sp], 16\n");
    printf("  ret\n");
}

/* ========================================================================= */
/*                          DISPATCHER ENTRY POINT                           */
/* ========================================================================= */

void gen_program(ASTNode *root, TargetArch target) {
    if (!root || root->type != AST_PROGRAM) {
        fprintf(stderr, "Codegen Error: Root node must be AST_PROGRAM\n");
        exit(1);
    }

    label_counter = 0;
    TargetArch resolved = resolve_target(target);

    printf("// Target Architecture: %s\n", target_name(resolved));

    if (resolved == TARGET_ARM64_MACOS) {
        printf(".cstring\n");
        printf(".p2align 2\n");
        printf("_fmt_int:\n");
        printf("  .asciz \"%%ld\\n\"\n");
        printf(".text\n");
    } else {
        printf(".section .rodata\n");
        printf("fmt_int:\n");
        printf("  .asciz \"%%ld\\n\"\n");
        printf(".text\n");
    }

    if (resolved == TARGET_X86_LINUX || resolved == TARGET_X86_MACOS) {
        printf(".intel_syntax noprefix\n");
    }

    for (int i = 0; i < root->program.count; i++) {
        ASTNode *fn = root->program.functions[i];
        switch (resolved) {
            case TARGET_ARM64_MACOS:
                gen_arm64_function(fn);
                break;
            case TARGET_X86_MACOS:
                gen_x86_function(fn, 1);
                break;
            case TARGET_X86_LINUX:
                gen_x86_function(fn, 0);
                break;
            default:
                fprintf(stderr, "Unknown target architecture\n");
                exit(1);
        }
    }
}