# Day 056 · Pointers: Addresses, & and *

_Pointers_

## Memory and addresses
Memory is a long row of bytes, each with a number: its **address**. A variable occupies some bytes starting at an address. The `&` operator gives that address.

## What is a pointer?
A **pointer** is a variable that stores an **address**.
```c
int marks = 85;
int *p = &marks;    // p "points to" marks
```
| Expression | Meaning | Value |
|------------|---------|-------|
| `marks` | the int | 85 |
| `&marks` | address of marks | e.g. 0x7ffe1000 |
| `p` | the address stored in p | 0x7ffe1000 |
| `*p` | the value at that address (**dereference**) | 85 |
| `&p` | address of the pointer itself | another address |

`*p = 90;` changes `marks` to 90.

## Declaration
`int *p;` — "p is a pointer to int". The type tells the compiler how many bytes to read at the address and how to interpret them. `int *p, q;` declares **one** pointer `p` and an int `q`! Write one declaration per line.

## NULL
A pointer that points nowhere should be `NULL` (from `<stddef.h>`, `<stdio.h>`, `<stdlib.h>`). Dereferencing NULL crashes the program (segmentation fault). Always initialize pointers: to a valid address or to NULL. Check before use: `if (p != NULL)`.

## Size of a pointer
All data pointers have the same size on a system: **8 bytes** on 64-bit, 4 bytes on 32-bit — whatever type they point to.

## Why pointers?
Changing caller variables from a function, efficient passing of big data (arrays, structs), dynamic memory (`malloc`), data structures (linked lists, trees), strings, accessing hardware registers in embedded systems.

## Examples

### Example 1: Address, pointer, dereference  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

int main(void)
{
    int marks = 85;
    int *p = &marks;

    printf("marks   = %d\n", marks);
    printf("&marks  = %p\n", (void *)&marks);
    printf("p       = %p (same address)\n", (void *)p);
    printf("*p      = %d (value at that address)\n", *p);
    printf("&p      = %p (where the pointer itself lives)\n", (void *)&p);

    *p = 90;                                  /* write through the pointer */
    printf("after *p = 90, marks = %d\n", marks);

    (*p)++;                                   /* parentheses needed: *p++ would move the pointer */
    printf("after (*p)++, marks = %d\n", marks);
    return 0;
}
```

### Example 2: Pointers of different types and their sizes  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int main(void)
{
    char c = 'Z';
    int i = 1000;
    double d = 3.75;

    char *pc = &c;
    int *pi = &i;
    double *pd = &d;

    printf("char  : value %c,  pointer size %zu, pointed-to size %zu\n", *pc, sizeof pc, sizeof *pc);
    printf("int   : value %d, pointer size %zu, pointed-to size %zu\n", *pi, sizeof pi, sizeof *pi);
    printf("double: value %.2f, pointer size %zu, pointed-to size %zu\n", *pd, sizeof pd, sizeof *pd);

    int *nothing = NULL;
    if (nothing == NULL)
        printf("nothing is NULL: never dereference it\n");
    return 0;
}
```

### Example 3: One pointer, many variables  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

int main(void)
{
    int a = 10, b = 20, c = 30;
    int *p;

    p = &a;  *p += 1;          /* a = 11 */
    p = &b;  *p *= 2;          /* b = 40 */
    p = &c;  *p = *p - 5;      /* c = 25 */
    printf("a = %d, b = %d, c = %d\n", a, b, c);

    int *q = p;                /* two pointers to the same variable */
    *q = 100;
    printf("c = %d, *p = %d, *q = %d, p == q: %d\n", c, *p, *q, p == q);
    return 0;
}
```

## Practice

1. Declare a `double` and a pointer to it; change the value through the pointer and print both.
2. Print the addresses of three consecutive `int` variables. Are they next to each other?
3. What is wrong with `int *p; *p = 5;`?
4. Explain the difference between `int *p, q;` and `int *p, *q;`.

---

[⬅ Day 055](../Day-055-Converting-Between-Strings-and-Numbers-sprintf-sscanf-atoi-and-strtol/README.md) · [🏠 Home](../README.md) · [Day 057 ➡](../Day-057-Pointer-Arithmetic/README.md)
