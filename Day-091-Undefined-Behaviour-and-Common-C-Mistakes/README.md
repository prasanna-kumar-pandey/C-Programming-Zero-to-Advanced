# Day 091 · Undefined Behaviour and Common C Mistakes

_Preprocessor and Advanced C_

## What is undefined behaviour (UB)?
For some operations the C standard says **anything may happen**: the program may work, crash, print garbage, or behave differently with optimisation. The compiler is allowed to assume UB never happens and optimise based on that — so UB bugs are sneaky.

## Common UB
| UB | Example |
|----|---------|
| out-of-bounds array access | `a[10]` for `int a[10]` |
| using an uninitialized variable | `int x; printf("%d", x);` |
| signed integer overflow | `INT_MAX + 1` |
| dereferencing NULL / dangling / wild pointers | |
| modifying a variable twice between sequence points | `i = i++ + 1;`, `a[i] = i++;` |
| modifying a string literal | `char *s = "hi"; s[0] = 'H';` |
| division by zero (integers) | |
| shift by ≥ width or negative | `1 << 32` |
| wrong printf format | `printf("%d", 3.5)` |
| missing return value used | non-void function ends without `return` |

## Also: unspecified and implementation-defined
- **Unspecified**: order of evaluation of function arguments and operands (`f(a(), b())`).
- **Implementation-defined**: `sizeof(int)`, whether `char` is signed, right shift of negative numbers.

## Common mistakes (not always UB, but bugs)
`=` vs `==`, `;` after `if`/`for`, missing `break` in switch, integer division, `scanf` without `&`, forgetting `'\0'` space, comparing strings with `==`, `sizeof` of a pointer instead of an array, off-by-one loops, missing `free`, floating-point `==`.

## Defence
Compile with **`-Wall -Wextra -Werror`** (and `-Wconversion -Wshadow` for stricter checks), test with `-fsanitize=address,undefined`, use static analysers (`cppcheck`, `clang-tidy`, `gcc -fanalyzer`).

## Examples

### Example 1: The sanitizer catches signed overflow and a bad shift  ([`example_1.c`](example_1.c))

```c
// NOSAN NORUN  (run it yourself: gcc -fsanitize=undefined example_1.c -o example_1 && ./example_1)
// WARNING EXPECTED: gcc may warn about the overflow because it can see it at compile time.
#include <stdio.h>
#include <limits.h>

int main(void)
{
    int big = INT_MAX;
    int r = big + 1;                 /* UB: signed overflow. UBSan: "signed integer overflow" */
    printf("INT_MAX + 1 = %d\n", r);

    int n = 32;
    unsigned x = 1u << n;            /* UB: shift by the full width. UBSan: "shift exponent 32 is too large" */
    printf("1u << 32 = %u\n", x);

    int a[5] = {0};
    int i = 5;
    printf("a[5] = %d\n", a[i]);     /* UB: out of bounds. ASan: "stack-buffer-overflow" */
    return 0;
}
```

### Example 2: Unspecified evaluation order and how to write it safely  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int counter = 0;
int next(void) { return ++counter; }

int main(void)
{
    /* UNSPECIFIED: the two calls may happen in either order.
       printf("%d %d\n", next(), next());   could print "1 2" or "2 1" */
    int first = next();
    int second = next();
    printf("%d %d (order made explicit)\n", first, second);

    /* UNDEFINED: i modified and used without a sequence point.
       int i = 1; i = i++ + ++i;            never write this */
    int i = 1;
    int j = i + 1;      /* write what you mean in separate steps */
    i += 2;
    printf("i = %d, j = %d\n", i, j);

    /* IMPLEMENTATION-DEFINED: is plain char signed? */
    char c = (char)200;
    printf("(char)200 = %d on this system (char is %s)\n", c, c < 0 ? "signed" : "unsigned");
    return 0;
}
```

### Example 3: Ten classic mistakes, all fixed  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <string.h>
#include <math.h>

int main(void)
{
    int x = 5;
    if (x == 5) printf("1. use == to compare, = assigns\n");

    int total = 0;
    for (int i = 0; i < 3; i++)           /* 2. no ';' right after for(...) */
        total += i;
    printf("2. total = %d\n", total);

    switch (x) { case 5: printf("3. break after each case\n"); break; default: break; }

    printf("4. average = %.2f (cast before dividing)\n", (double)7 / 2);

    char a[] = "hello", b[] = "hello";
    printf("5. strcmp for strings: %s\n", strcmp(a, b) == 0 ? "equal" : "different");

    char name[6];                           /* 6. room for the '\0' */
    strcpy(name, "Ravi1");
    printf("6. %s fits in %zu bytes\n", name, sizeof name);

    int arr[4] = {1, 2, 3, 4};
    for (int i = 0; i < 4; i++) { }         /* 7. i < n, not i <= n */
    printf("7. elements: %zu (sizeof array / sizeof element)\n", sizeof arr / sizeof arr[0]);

    double p = 0.1 + 0.2;
    printf("8. compare doubles with a tolerance: %s\n", fabs(p - 0.3) < 1e-9 ? "equal" : "different");

    unsigned u = 0;
    if (u > 0 && u - 1 < 10) { }            /* 9. u - 1 would wrap around to a huge number */
    printf("9. unsigned underflow avoided\n");

    int n;
    if (sscanf("42", "%d", &n) == 1)        /* 10. pass the address and check the result */
        printf("10. read %d\n", n);
    return 0;
}
```

## Practice

1. Compile your old programs with `-Wall -Wextra -Wconversion -Wshadow` and fix every warning.
2. Run three programs with `-fsanitize=address,undefined` and fix whatever they report.
3. Explain why `a[i] = i++;` is undefined.
4. Find the bug: `char *s; scanf("%s", s);`

---

[⬅ Day 090](../Day-090-Modern-C-C99-C11-and-C23-Features/README.md) · [🏠 Home](../README.md) · [Day 092 ➡](../Day-092-Error-Handling-Patterns-errno-assert-Return-Codes-and-setjmp/README.md)
