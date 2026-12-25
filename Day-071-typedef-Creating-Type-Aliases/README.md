# Day 071 · typedef: Creating Type Aliases

_Structures, Unions and Enums_

## typedef gives a new name to an existing type
```c
typedef unsigned long long u64;
typedef struct { double re, im; } Complex;       // anonymous struct with a name
typedef struct Node Node;                         // so you can write Node instead of struct Node
typedef int (*Compare)(const void *, const void *);   // function pointer type
typedef double Matrix3[3][3];                     // array type
```

## Why use typedef?
- **Shorter, clearer code**: `Complex z;` instead of `struct Complex z;`.
- **Portability**: change one line to switch `float` to `double` everywhere (`typedef double real;`).
- **Readable function pointers**.
- **Embedded** code: `uint8_t`, `uint32_t` from stdint.h are typedefs.

## typedef vs. #define
| | typedef | #define |
|---|---|---|
| Handled by | compiler (real type) | preprocessor (text replacement) |
| Scope | normal C scope | from the definition to the end of the file |
| Pointers | `typedef char *str; str a, b;` → both are pointers | `#define str char *` → `str a, b;` makes only `a` a pointer! |

## Style note
Some style guides (e.g. Linux kernel) avoid typedef for structs so that `struct` stays visible; others use it everywhere. Both are fine: be consistent.

## Examples

### Example 1: typedef for structs, numbers and arrays  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <math.h>

typedef double Real;                    /* switch precision in one place */
typedef struct { Real re, im; } Complex;
typedef struct { Real r, theta_deg; } Polar;
typedef Real Vector3[3];

Polar to_polar(Complex z)
{
    Polar p = {hypot(z.re, z.im), atan2(z.im, z.re) * 180 / acos(-1.0)};
    return p;
}

Real dot(const Vector3 a, const Vector3 b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

int main(void)
{
    Complex z = {3, 4};
    Polar p = to_polar(z);
    printf("%.1f + %.1fj = %.1f at %.2f degrees\n", z.re, z.im, p.r, p.theta_deg);

    Vector3 force = {2, 0, 1}, displacement = {5, 3, 4};
    printf("work = F . d = %.1f J\n", dot(force, displacement));
    return 0;
}
```

### Example 2: typedef with linked structures and function pointers  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

typedef struct Node Node;          /* forward typedef */
struct Node {
    int data;
    Node *next;                    /* now we can write Node instead of struct Node */
};

typedef int (*Predicate)(int);     /* a type for "function taking int, returning int" */

int is_positive(int x) { return x > 0; }
int is_multiple_of_3(int x) { return x % 3 == 0; }

int count(const Node *head, Predicate test)
{
    int n = 0;
    for (const Node *p = head; p; p = p->next)
        if (test(p->data)) n++;
    return n;
}

int main(void)
{
    Node n4 = {-6, NULL}, n3 = {9, &n4}, n2 = {-2, &n3}, n1 = {12, &n2};
    Predicate tests[] = {is_positive, is_multiple_of_3};
    const char *names[] = {"positive", "multiple of 3"};
    for (int i = 0; i < 2; i++)
        printf("%s: %d\n", names[i], count(&n1, tests[i]));
    return 0;
}
```

### Example 3: The #define pitfall that typedef avoids  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

#define STRING_MACRO char *
typedef char *string_t;

int main(void)
{
    STRING_MACRO a, b;        /* expands to: char *a, b;   -> b is a plain char! */
    string_t c, d;            /* both c and d are char *   */

    a = "alpha";
    b = 'B';
    c = "gamma";
    d = "delta";
    printf("a = %s, b = %c (just a char), c = %s, d = %s\n", a, b, c, d);
    printf("sizeof b = %zu, sizeof d = %zu\n", sizeof b, sizeof d);
    return 0;
}
```

## Practice

1. Create `typedef struct {...} Student;` and rewrite an earlier program with it.
2. Create a typedef for a function pointer `double (*)(double)` and build a table of math functions (sin, cos, sqrt).
3. Use `typedef float real;` in a program, then change it to double and compare the output precision.
4. Explain why `#define INT_PTR int *` is dangerous.

---

[⬅ Day 070](../Day-070-Structures-with-Pointers-and-Functions/README.md) · [🏠 Home](../README.md) · [Day 072 ➡](../Day-072-Unions/README.md)
