#include <stdio.h>
#include <stdlib.h>
#include "lexer/lexer.h"
#include "parser/parser.h"
#include "codegen/codegen.h"

int main(int argc, char **argv)
{
    const char *code = NULL;
    char *file_buffer = NULL;

    if (argc > 1)
    {
        FILE *f = fopen(argv[1], "rb");
        if (!f)
        {
            perror("fopen");
            return 1;
        }
        fseek(f, 0, SEEK_END);
        long sz = ftell(f);
        fseek(f, 0, SEEK_SET);

        file_buffer = malloc(sz + 1);
        if (!file_buffer)
        {
            fprintf(stderr, "Fatal: Out of memory\n");
            fclose(f);
            return 1;
        }

        fread(file_buffer, 1, sz, f);
        file_buffer[sz] = '\0';
        fclose(f);
        code = file_buffer;
    }
    else
    {
        code =
            "def factorial(n) {\n"
    "    if (n < 2) {\n"
    "        return 1;\n"
    "    } else {\n"
    "        return n * factorial(n - 1);\n"
    "    }\n"
    "}\n"
    "\n"
    "def main() {\n"
    "    print(factorial(6));\n"
    "    print(factorial(7));\n"
    "    return 0;\n"
    "}\n";
    }

    Lexer lex = lexer_init(code);
    ASTNode *ast = parse_program(&lex);

    gen_program(ast, TARGET_AUTO);

    if (file_buffer)
    {
        free(file_buffer);
    }

    return 0;
}