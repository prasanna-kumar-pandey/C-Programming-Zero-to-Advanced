# Day 004 · How a C Program is Built: Preprocessing, Compiling, Assembling, Linking

_Introduction_

## From source code to a running program
```
hello.c ──preprocessor──▶ hello.i ──compiler──▶ hello.s ──assembler──▶ hello.o ──linker──▶ hello (executable)
           (cpp)             (C without #)         (assembly)             (machine code)      (+ library code)
```

| Stage | What happens | See it with |
|-------|--------------|-------------|
| **Preprocessing** | `#include` files are pasted in, `#define` macros replaced, comments removed, `#if` blocks chosen | `gcc -E hello.c -o hello.i` |
| **Compilation** | C code is checked for errors and translated to **assembly** for your CPU | `gcc -S hello.c` → `hello.s` |
| **Assembly** | assembly turned into **machine code** (object file) | `gcc -c hello.c` → `hello.o` |
| **Linking** | your object files joined with each other and with **library** code (e.g. `printf` from libc), producing the executable | `gcc hello.o -o hello` |
| **Loading** | when you run it, the OS loads the program into memory and calls `main` | `./hello` |

`gcc -save-temps hello.c` keeps all intermediate files.

## Kinds of errors
| Error | When | Example |
|-------|------|---------|
| **Preprocessor error** | preprocessing | `#include <stdioo.h>`: file not found |
| **Syntax / compile error** | compilation | missing `;`, undeclared variable |
| **Linker error** | linking | `undefined reference to 'sqrt'` (forgot `-lm`), calling a function that is declared but never defined |
| **Runtime error** | while running | division by zero, reading a NULL pointer (crash: "Segmentation fault") |
| **Logical error** | output is wrong | using `<` instead of `<=` |

## Compiled vs. interpreted
C is **compiled**: you translate once, then run the fast machine code many times. Python is **interpreted**: the interpreter reads your code every time it runs. That is a big reason why C is faster.

## Header files vs. libraries
- A **header** (`stdio.h`) contains **declarations** ("there is a function printf that takes …").
- The **library** (`libc`) contains the compiled **definitions** (the actual code), added by the linker.

## Examples

### Example 1: A program to inspect with -E, -S and -c  ([`example_1.c`](example_1.c))

```c
// Try:  gcc -E example_1.c | tail -20     (after preprocessing: the macro is replaced, comments gone)
//       gcc -S example_1.c                (creates example_1.s: assembly)
//       gcc -c example_1.c                (creates example_1.o: object file)
//       gcc example_1.o -o example_1      (links it into a program)
#include <stdio.h>

#define PI 3.14159        /* replaced by the preprocessor */

int main(void)
{
    double r = 2.0;
    /* this comment disappears after preprocessing */
    printf("Area of a circle with radius %.1f = %.4f\n", r, PI * r * r);
    return 0;
}
```

### Example 2: Building a program from two source files (separate compilation)  ([`example_2.c`](example_2.c))

```c
// Compile: gcc example_2.c helper.c -o example_2
// Run: ./example_2
// Step by step: gcc -c example_2.c ; gcc -c helper.c ; gcc example_2.o helper.o -o example_2
#include <stdio.h>

int add(int a, int b);      /* declared here, defined in helper.c */

int main(void)
{
    printf("7 + 5 = %d\n", add(7, 5));
    return 0;
}
```

### The second file used by example 2  ([`helper.c`](helper.c))

```c
/* helper.c: contains the definition of add() */
int add(int a, int b)
{
    return a + b;
}
```

### Example 3: Conditional compilation chooses code before compiling  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

#define DEBUG 1

int main(void)
{
    int voltage = 230;
#if DEBUG
    printf("[debug] voltage variable = %d\n", voltage);
#endif

#ifdef _WIN32
    printf("Built for Windows\n");
#elif defined(__linux__)
    printf("Built for Linux\n");
#elif defined(__APPLE__)
    printf("Built for macOS\n");
#else
    printf("Built for another system\n");
#endif
    return 0;
}
```

## Practice

1. Run `gcc -save-temps` on example 1 and open the `.i` and `.s` files. How many lines does the `.i` file have? Why so many?
2. Compile only `example_2.c` without `helper.c`. Which stage fails and what is the message?
3. Write an example of each error type: syntax, linker, runtime and logical.
4. Change `DEBUG` to 0 in example 3 and look at the `-E` output.

---

[⬅ Day 003](../Day-003-Your-First-Program-Structure-of-a-C-Program/README.md) · [🏠 Home](../README.md) · [Day 005 ➡](../Day-005-Building-Blocks-Character-Set-Tokens-Keywords-Identifiers-and-Comments/README.md)
