// main.c
#include <stdio.h>
#include "parser.h"

int main(void) {
    const char *code =
        "def main() {\n"
        "    let x = 5;\n"
        "    let y = x + 10 * 2;\n"
        "    return y;\n"
        "}\n";

    printf("=== Input Code ===\n%s\n", code);

    Lexer lex = new_lexer(code);
    ASTNode *program = parse_program(&lex);

    printf("=== Parsed Abstract Syntax Tree (AST) ===\n");
    ast_print(program, 0);

    return 0;
}