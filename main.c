// main.c
#include <stdio.h>
#include <stdlib.h>
#include "token.h"
#include "parser.h"
#include "codegen.h"

int main() {
    const char *code =
        "def main() {\n"
        "    let x = 5;\n"
        "    let y = x + 10 * 2;\n"
        "    return y;\n"
        "}\n";

    Lexer lex = new_lexer(code);
    ASTNode *ast = parse_program(&lex);

    gen_program(ast, TARGET_AUTO);

    return 0;
}