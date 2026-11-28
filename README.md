# Myc: A Multi-Target Native Compiler

A small compiler written in C11 that translates a procedural, C-style language into native assembly. It supports macOS ARM64 (Apple Silicon), macOS x86-64, and Linux x86-64.

The compiler currently generates assembly for the host architecture automatically. The generated assembly can be assembled and linked with the standard C runtime.

---

## Language

Myc has signed 64-bit integers and C-style truth values: `0` is false and every other integer is true.

### Variables

Variables are declared with `let` and must have an initial value.

```text
let x = 10;
```

Use an assignment to change an existing variable:

```text
x = x + 1;
```

### Operators

| Precedence | Operators | Description |
|:---|:---|:---|
| Highest | `(...)`, literals, identifiers, function calls | Primary expressions |
| | `*`, `/` | Integer multiplication and signed division |
| | `+`, `-` | Addition and subtraction |
| Lowest | `==`, `!=`, `<`, `>` | Equality and relational comparisons |

All binary operators are evaluated left-to-right within their precedence level.

### Control Flow

```text
if (x > 10) {
    return 1;
} else {
    return 0;
}
```

The `else` clause is optional, and `else if` chains are supported.

```text
let count = 0;

while (count < 5) {
    count = count + 1;
}
```

### Functions

Functions are declared with `def`. The program entry point is `main`.

```text
def factorial(n) {
    if (n < 2) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

def main() {
    print(factorial(6));
    return 0;
}
```

Functions can have parameters and return an integer expression. The ARM64 backend supports up to 8 arguments; the x86-64 backend uses the six register-passing arguments supported by its implementation. A function that reaches the end of its body without `return` executes the target-specific function epilogue.

### Printing

`print(expr);` evaluates an integer expression and writes the value followed by a newline to standard output.

```text
print(42);
```

The source lexer recognizes `//` comments.

---

## Formal Grammar

```ebnf
Program       ::= FunctionDecl* EOF
FunctionDecl  ::= "def" IDENT "(" ParamList? ")" Block
ParamList     ::= IDENT ("," IDENT)*

Block         ::= "{" Statement* "}"
Statement     ::= VarDecl
                | Assignment
                | ReturnStmt
                | IfStmt
                | WhileStmt
                | PrintStmt

VarDecl       ::= "let" IDENT "=" Expr ";"
Assignment    ::= IDENT "=" Expr ";"
ReturnStmt    ::= "return" Expr ";"
IfStmt        ::= "if" "(" Expr ")" Block ("else" (IfStmt | Block))?
WhileStmt     ::= "while" "(" Expr ")" Block
PrintStmt     ::= "print" "(" Expr ")" ";"

Expr          ::= Relational
Relational    ::= Additive (("==" | "!=" | "<" | ">") Additive)*
Additive      ::= Multiplicative (("+" | "-") Multiplicative)*
Multiplicative ::= Primary (("*" | "/") Primary)*
Primary       ::= INT_LIT
                | IDENT "(" ArgList? ")"
                | IDENT
                | "(" Expr ")"
ArgList       ::= Expr ("," Expr)*
```

---

## Project Structure

```text
.
├── Makefile
├── README.md
├── ast/
│   ├── ast.c
│   └── ast.h
├── codegen/
│   ├── codegen.c
│   └── codegen.h
├── lexer/
│   ├── lexer.c
│   └── lexer.h
├── main.c
├── parser/
│   ├── parser.c
│   └── parser.h
├── token/
│   ├── token.c
│   └── token.h
└── utils/
    ├── constants.h
    ├── utils.c
    └── utils.h
```

---

## Compiler Pipeline

```text
Source text
    |
    v
Lexer -> Tokens
    |
    v
Parser -> Abstract Syntax Tree
    |
    v
Code generator -> Native assembly
    |
    v
Assembler and linker -> Executable
```

### Target selection

By default, `main.c` passes `TARGET_AUTO` to the code generator, which selects:

- ARM64 assembly on macOS Apple Silicon
- x86-64 assembly on Linux
- x86-64 assembly on macOS Intel or Rosetta

### ARM64

The ARM64 backend:

- Keeps stack frames 16-byte aligned
- Passes up to 8 integer arguments in `x0` through `x7`
- Uses Darwin-style symbols with a leading underscore
- Calls `_printf` for `print`

### x86-64

The x86-64 backend:

- Uses Intel assembly syntax
- Passes integer arguments through `rdi`, `rsi`, `rdx`, `rcx`, `r8`, and `r9`
- Calls `printf` on Linux and `_printf` on macOS
- Zeroes `al` before variadic `printf` calls

---

## Building and Running

### Prerequisites

- A C11 compiler, such as `gcc` or `clang`
- GNU Make
- `clang` for the Makefile's `test` target

### Build the compiler

```bash
make
```

This creates `./myc`.

### Compile a source file

```bash
./myc input.txt > out.s
```

Running `./myc` without a filename compiles a built-in factorial example.

### Assemble and link

On Linux:

```bash
clang out.s -o program
./program
```

On macOS:

```bash
clang out.s -o program
./program
```

The test target uses the built-in example:

```bash
make test
```

It builds `myc`, generates `out.s`, assembles and links `program`, and runs the executable.

### Clean build outputs

```bash
make clean
```
