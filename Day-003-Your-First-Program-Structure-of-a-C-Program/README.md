# Day 003 · Your First Program: Structure of a C Program

_Introduction_

## Hello World, line by line
```c
#include <stdio.h>          // 1. preprocessor directive: bring in printf's declaration

int main(void)              // 2. main function: execution starts here
{                           // 3. body begins
    printf("Hello\n");      // 4. a statement, ends with ;
    return 0;               // 5. 0 tells the operating system "success"
}                           // 6. body ends
```

## The general structure
```
1. Documentation (comments: what the program does, author, date)
2. Preprocessor directives (#include, #define)
3. Global declarations (global variables, function prototypes)
4. main() function
5. Other (user-defined) functions
```

## Rules to remember
- C is **case-sensitive**: `printf` ≠ `Printf`, `main` ≠ `Main`.
- Every statement ends with a **semicolon** `;`.
- Blocks are enclosed in **braces** `{ }`.
- `main` must return `int`. Write `int main(void)` (no arguments) or `int main(int argc, char *argv[])` (command-line arguments, covered later). `void main()` is wrong in standard C.
- `return 0;` = success; any other value = error. (In C99+, reaching the end of main returns 0 automatically, but writing it is good style.)
- White space (spaces, tabs, new lines) does not matter to the compiler, but matters to humans: indent consistently (4 spaces).

## Escape sequences in strings
| Sequence | Meaning |
|----------|---------|
| `\n` | new line |
| `\t` | tab |
| `\\` | backslash |
| `\"` | double quote |
| `\'` | single quote |
| `\0` | null character (end of string) |
| `\a` | alert (beep) |
| `\r` | carriage return |
| `%%` | a percent sign inside printf |

## Examples

### Example 1: Hello World with the full program structure  ([`example_1.c`](example_1.c))

```c
/*
 * Program : Welcome message
 * Author  : Prasanna Kumar Pandey
 * Purpose : show the structure of a C program
 */
#include <stdio.h>              /* preprocessor directive */

#define COLLEGE "NIT Kurukshetra"   /* a constant */

void greet(void);               /* function prototype (declaration) */

int main(void)
{
    printf("Hello, World!\n");
    greet();                    /* call a user-defined function */
    return 0;
}

void greet(void)                /* function definition */
{
    printf("Welcome to C programming at %s.\n", COLLEGE);
}
```

### Example 2: Escape sequences  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int main(void)
{
    printf("Line 1\nLine 2\n");
    printf("Name\tBranch\tYear\n");
    printf("Ravi\tEE\t2\n");
    printf("A backslash: \\   a quote: \"C\"   a single quote: \'\n");
    printf("Discount: 50%%\n");
    printf("Path on Windows: C:\\Users\\student\\code\n");
    return 0;
}
```

### Example 3: Printing a simple pattern and a box  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

int main(void)
{
    printf("*\n");
    printf("**\n");
    printf("***\n");
    printf("****\n\n");

    printf("+----------------------+\n");
    printf("|   SEMESTER RESULT    |\n");
    printf("+----------------------+\n");
    printf("| Maths      |   88    |\n");
    printf("| Circuits   |   92    |\n");
    printf("+----------------------+\n");
    return 0;
}
```

## Practice

1. Print your biodata (name, father's name, date of birth, city) using `\t` to align the values.
2. Print the following using only printf: `"C" is 'fun' \ 100%`.
3. Remove a semicolon from example 1 and read the compiler's error message. Which line does it point to?
4. Print a big letter C made of `*` characters (5 lines).

---

[⬅ Day 002](../Day-002-Setup-Installing-a-C-Compiler-and-an-Editor/README.md) · [🏠 Home](../README.md) · [Day 004 ➡](../Day-004-How-a-C-Program-is-Built-Preprocessing-Compiling-Assembling-Linking/README.md)
