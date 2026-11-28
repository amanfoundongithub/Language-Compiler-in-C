#ifndef CODEGEN_H_
#define CODEGEN_H_

#include "../ast/ast.h"

typedef enum {
    TARGET_AUTO,
    TARGET_X86_LINUX,
    TARGET_X86_MACOS,
    TARGET_ARM64_MACOS
} TargetArch;

void        gen_program(ASTNode* root, TargetArch target);
const char* target_name(TargetArch target);

#endif 