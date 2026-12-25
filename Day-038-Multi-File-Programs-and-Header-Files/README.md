# Day 038 · Multi-File Programs and Header Files

_Functions_

## Why split a program?
Real programs have thousands of lines. We split them into **modules**: each module has
- a **header file** (`.h`): the **interface** — prototypes, constants, type definitions, `extern` declarations;
- a **source file** (`.c`): the **implementation** — function definitions.

Other files `#include "module.h"` to use it.

## Include guards
If a header is included twice (directly and through another header), its contents would be defined twice. Guard every header:
```c
#ifndef MATHUTILS_H
#define MATHUTILS_H
/* ... declarations ... */
#endif
```
(`#pragma once` does the same and is supported by all major compilers, but is not standard.)

## `<...>` vs. `"..."`
- `#include <stdio.h>`: search the system include directories.
- `#include "mathutils.h"`: search the current directory first.

## What goes in a header — and what not
| Put in .h | Keep in .c |
|-----------|------------|
| function prototypes | function definitions |
| `#define` constants, macros | `static` helper functions |
| `typedef`, `struct` definitions | global variable **definitions** |
| `extern` declarations | |

## Building
```
gcc main.c mathutils.c -o app        # all at once
gcc -c mathutils.c                    # or separately: compile each file to .o
gcc -c main.c
gcc main.o mathutils.o -o app         # link
```
Only changed files need recompiling. **Makefiles** automate this (Advanced phase).

## Examples

### Main program using a small math module  ([`main.c`](main.c))

```c
// Compile: gcc main.c mathutils.c -o app -lm
// Run: ./app
#include <stdio.h>
#include "mathutils.h"

int main(void)
{
    printf("Module version: %s\n", MATHUTILS_VERSION);
    printf("factorial(10) = %llu\n", mu_factorial(10));
    printf("is_prime(97)  = %d\n", mu_is_prime(97));
    printf("gcd(84, 36)   = %d\n", mu_gcd(84, 36));
    printf("mean of 4 values = %.2f\n", mu_mean((double[]){2.5, 3.5, 4.0, 6.0}, 4));
    printf("functions called so far: %d\n", mu_calls);
    return 0;
}
```

### The header: the interface of the module  ([`mathutils.h`](mathutils.h))

```c
#ifndef MATHUTILS_H            /* include guard */
#define MATHUTILS_H

#define MATHUTILS_VERSION "1.0"

extern int mu_calls;           /* defined in mathutils.c */

unsigned long long mu_factorial(int n);
int mu_is_prime(int n);
int mu_gcd(int a, int b);
double mu_mean(const double values[], int count);

#endif /* MATHUTILS_H */
```

### The implementation  ([`mathutils.c`](mathutils.c))

```c
#include "mathutils.h"         /* the .c file includes its own header: the compiler checks they match */

int mu_calls = 0;              /* definition of the shared counter */

static void count_call(void)   /* private helper: not in the header */
{
    mu_calls++;
}

unsigned long long mu_factorial(int n)
{
    count_call();
    unsigned long long f = 1;
    for (int i = 2; i <= n; i++)
        f *= i;
    return f;
}

int mu_is_prime(int n)
{
    count_call();
    if (n < 2) return 0;
    for (int d = 2; d * d <= n; d++)
        if (n % d == 0) return 0;
    return 1;
}

int mu_gcd(int a, int b)
{
    count_call();
    while (b != 0) {
        int r = a % b;
        a = b;
        b = r;
    }
    return a;
}

double mu_mean(const double values[], int count)
{
    count_call();
    double sum = 0;
    for (int i = 0; i < count; i++)
        sum += values[i];
    return count > 0 ? sum / count : 0;
}
```

## Practice

1. Create a module `geometry.h` / `geometry.c` with area and perimeter functions for circle, rectangle and triangle, and use it from `main.c`.
2. Remove the include guard and include `mathutils.h` twice in `main.c`. What error appears?
3. Build the program step by step with `gcc -c` and then link the `.o` files.
4. Try to call the static function `count_call()` from `main.c`. What does the linker say?

---

[⬅ Day 037](../Day-037-Recursion-Problems-Tower-of-Hanoi-Ackermann-and-Backtracking/README.md) · [🏠 Home](../README.md) · [Day 039 ➡](../Day-039-Arrays-Declaration-Initialization-and-Indexing/README.md)
