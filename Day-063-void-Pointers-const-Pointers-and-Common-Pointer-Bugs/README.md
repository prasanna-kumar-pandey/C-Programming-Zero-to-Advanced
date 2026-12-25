# Day 063 · void Pointers, const Pointers and Common Pointer Bugs

_Pointers_

## void * — the generic pointer
A `void *` can hold the address of **any** data type. It cannot be dereferenced or used in arithmetic directly: cast it to a real type first. `malloc` returns `void *`; `memcpy`, `memset` and `qsort` take `void *`. This is how C writes generic code.

## const and pointers: four combinations
| Declaration | Can change the data? | Can change the pointer? |
|-------------|----------------------|------------------------|
| `int *p` | yes | yes |
| `const int *p` (= `int const *p`) | **no** | yes |
| `int *const p` | yes | **no** |
| `const int *const p` | no | no |
Read right to left: `int *const p` = "p is a const pointer to int".

## Common pointer bugs
| Bug | Example | Prevention |
|-----|---------|------------|
| **Wild** (uninitialized) pointer | `int *p; *p = 5;` | always initialize (to NULL or a valid address) |
| **NULL dereference** | `*NULL` → crash | check before use |
| **Dangling** pointer | using memory after `free` or after the variable's scope ended | set to NULL after free; don't return addresses of locals |
| **Out of bounds** | `p[10]` for a 10-element array | track sizes |
| **Memory leak** | `malloc` without `free` | free everything you allocate |
| **Double free** | `free(p); free(p);` | set `p = NULL` after free |
| Type confusion | reading an `int` through a `double *` | match types; use `void *` only with care |

Tools: compile with `-Wall -Wextra -g -fsanitize=address,undefined`, or run with **Valgrind** (Dynamic Memory phase).

## Examples

### Example 1: void pointers: one function for many types  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <string.h>

void print_value(const void *p, char type)
{
    switch (type) {
    case 'i': printf("int    %d\n", *(const int *)p); break;
    case 'd': printf("double %.3f\n", *(const double *)p); break;
    case 'c': printf("char   %c\n", *(const char *)p); break;
    case 's': printf("string %s\n", (const char *)p); break;
    }
}

void swap_any(void *a, void *b, size_t size)     /* works for any type */
{
    unsigned char tmp[64];
    if (size > sizeof tmp) return;
    memcpy(tmp, a, size);
    memcpy(a, b, size);
    memcpy(b, tmp, size);
}

int main(void)
{
    int i = 42; double d = 3.142; char c = 'Q';
    print_value(&i, 'i');
    print_value(&d, 'd');
    print_value(&c, 'c');
    print_value("hello", 's');

    double x = 1.5, y = 9.75;
    swap_any(&x, &y, sizeof x);
    printf("after swap_any: x = %.2f, y = %.2f\n", x, y);

    void *vp = &i;
    int *ip = vp;                     /* void* converts to any object pointer without a cast in C */
    printf("through void*: %d\n", *ip);
    return 0;
}
```

### Example 2: const with pointers  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int sum(const int *a, int n)         /* the function promises not to change a[] */
{
    int s = 0;
    for (int i = 0; i < n; i++) s += a[i];
    /* a[0] = 0;   error: assignment of read-only location */
    return s;
}

int main(void)
{
    int x = 1, y = 2;

    const int *p1 = &x;     /* data is read-only through p1, pointer can move */
    p1 = &y;
    /* *p1 = 5;    error */

    int *const p2 = &x;     /* pointer is fixed, data can change */
    *p2 = 50;
    /* p2 = &y;    error */

    const int *const p3 = &y;   /* nothing can change */
    printf("*p1 = %d, x = %d, *p3 = %d\n", *p1, x, *p3);

    int data[] = {1, 2, 3, 4};
    printf("sum = %d\n", sum(data, 4));
    return 0;
}
```

### Example 3: Avoiding wild, NULL and dangling pointers  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <stdlib.h>

int *find(int *a, int n, int key)
{
    for (int i = 0; i < n; i++)
        if (a[i] == key) return &a[i];
    return NULL;                       /* "not found" */
}

int main(void)
{
    int *p = NULL;                      /* initialized: never wild */

    int a[] = {4, 8, 15, 16, 23, 42};
    p = find(a, 6, 99);
    if (p == NULL)                      /* always check before dereferencing */
        printf("99 not found\n");
    p = find(a, 6, 23);
    if (p != NULL)
        printf("found %d at index %td\n", *p, p - a);

    int *heap = malloc(sizeof *heap);
    if (heap == NULL) return 1;
    *heap = 7;
    printf("heap value = %d\n", *heap);
    free(heap);
    heap = NULL;                        /* no dangling pointer, and free(NULL) is harmless */
    free(heap);
    printf("pointer set to NULL after free\n");
    return 0;
}
```

## Practice

1. Write a generic `void print_array(const void *a, int n, size_t size, void (*print)(const void *))`.
2. Decide for each declaration what may change: `const char *s`, `char *const s`, `const char *const s`.
3. Write a program with a dangling pointer, run it with `-fsanitize=address`, and read the report.
4. Why can't you do `void *p; p++;` in standard C?

---

[⬅ Day 062](../Day-062-Function-Pointers-and-Callbacks/README.md) · [🏠 Home](../README.md) · [Day 064 ➡](../Day-064-Dynamic-Memory-malloc-and-free/README.md)
