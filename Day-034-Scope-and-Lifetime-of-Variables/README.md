# Day 034 · Scope and Lifetime of Variables

_Functions_

## Scope: where a name can be used
| Scope | Declared | Visible |
|-------|----------|---------|
| **Block (local)** | inside `{ }` (also function parameters, `for` variables) | from the declaration to the end of the block |
| **File (global)** | outside all functions | from the declaration to the end of the file (other files with `extern`) |
| **Function prototype** | parameter names in a prototype | only in the prototype |
| **Function** | labels for `goto` | the whole function |

## Lifetime: how long the variable exists
| Variable | Lifetime | Initial value |
|----------|----------|---------------|
| local (automatic) | created when the block starts, destroyed when it ends | **garbage** if not initialized |
| global | the whole program | **0** |
| `static` local | the whole program, but visible only in its block | 0, initialized once |
| dynamic (`malloc`) | until `free` | garbage (`calloc`: 0) |

## Shadowing
A local variable with the same name as a global (or an outer block's variable) **hides** it inside the block. Legal, but confusing: avoid it (`-Wshadow` warns).

## Globals: use sparingly
Globals are easy but make programs hard to understand and test (any function can change them). Prefer passing values as parameters. Constants (`const` globals) are fine.

## Never return the address of a local variable
It is destroyed when the function returns; the pointer "dangles".

## Examples

### Example 1: Local, global and block scope  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

int counter = 0;                /* global: visible in every function below */

void increment(void)
{
    counter++;                  /* uses the global */
    int local = 10;             /* exists only during this call */
    local++;
    printf("  increment(): counter = %d, local = %d\n", counter, local);
}

int main(void)
{
    increment();
    increment();

    int x = 1;
    {                           /* an inner block */
        int y = 2;
        printf("inside the block: x = %d, y = %d\n", x, y);
    }
    /* printf("%d", y);  error: y is not visible here */

    for (int i = 0; i < 2; i++) { /* i exists only in the loop */ }
    printf("global counter in main = %d\n", counter);
    return 0;
}
```

### Example 2: Shadowing: an inner name hides an outer one  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int value = 100;                    /* global */

int main(void)
{
    printf("global value = %d\n", value);
    int value = 5;                  /* local: hides the global inside main */
    printf("local value  = %d\n", value);
    {
        int value = 1;              /* hides main's value inside this block */
        printf("inner value  = %d\n", value);
    }
    printf("back in main = %d\n", value);
    return 0;
}
```

### Example 3: Lifetime: automatic vs. static local variables  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

void visit(void)
{
    int automatic = 0;          /* created fresh on every call */
    static int total = 0;       /* created once, keeps its value between calls */
    automatic++;
    total++;
    printf("automatic = %d, static total = %d\n", automatic, total);
}

int next_id(void)               /* a typical use of static: a generator */
{
    static int id = 1000;
    return ++id;
}

int main(void)
{
    for (int i = 0; i < 3; i++)
        visit();
    /* Call next_id() in separate statements: the order in which the arguments
       of ONE printf call are evaluated is unspecified (gcc goes right to left). */
    int first = next_id();
    int second = next_id();
    int third = next_id();
    printf("IDs: %d %d %d\n", first, second, third);
    return 0;
}
```

## Practice

1. Predict the output of example 2 if the line `int value = 5;` is removed.
2. Write a function `count_calls()` that prints how many times it has been called.
3. What is wrong with `int *f(void) { int x = 5; return &x; }`? Compile with `-Wall`.
4. Rewrite a program that uses 3 global variables so that it passes them as parameters.

---

[⬅ Day 033](../Day-033-Parameters-Arguments-and-Call-by-Value/README.md) · [🏠 Home](../README.md) · [Day 035 ➡](../Day-035-Storage-Classes-auto-register-static-and-extern/README.md)
