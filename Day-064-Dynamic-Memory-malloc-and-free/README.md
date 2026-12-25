# Day 064 · Dynamic Memory: malloc and free

_Dynamic Memory_

## Why dynamic memory?
Arrays need their size at compile time (or a VLA on the small stack). With **dynamic allocation** the program asks for memory **while running**, as much as it needs, and keeps it until it explicitly frees it. The memory comes from the **heap**.

## malloc
```c
#include <stdlib.h>
int *a = malloc(n * sizeof *a);     // n ints, uninitialized (garbage)
if (a == NULL) { /* out of memory */ }
...
free(a);                            // give it back
a = NULL;
```
- Returns `void *` (no cast needed in C), or **NULL** if it fails: always check.
- Use `sizeof *a` instead of `sizeof(int)`: it stays correct if the type changes.
- The memory is **not initialized**.

## free
- Every `malloc`/`calloc`/`realloc` needs exactly **one** `free`.
- After `free`, the pointer is dangling: set it to NULL.
- Freeing memory not obtained from malloc, or freeing twice, is undefined behaviour.
- `free(NULL)` does nothing (safe).

## Stack vs. heap
| | Stack | Heap |
|---|---|---|
| Used for | local variables, function calls | `malloc` memory |
| Size | small (~1–8 MB) | large (most of RAM) |
| Lifetime | automatic (until the block ends) | until `free` |
| Speed | very fast | slower to allocate |
| Errors | stack overflow | leaks, fragmentation |

## Examples

### Example 1: An array whose size is chosen at run time  ([`example_1.c`](example_1.c))

```c
// Input: 5
// Input: 12.5 18.2 9.7 22.1 15.0
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n;
    printf("How many readings? ");
    if (scanf("%d", &n) != 1 || n <= 0) return 1;

    double *r = malloc(n * sizeof *r);
    if (r == NULL) {
        printf("Out of memory\n");
        return 1;
    }

    printf("Enter %d readings: ", n);
    for (int i = 0; i < n; i++)
        scanf("%lf", &r[i]);              /* use it like an array */

    double sum = 0, max = r[0];
    for (int i = 0; i < n; i++) {
        sum += r[i];
        if (r[i] > max) max = r[i];
    }
    printf("\naverage %.2f, maximum %.2f\n", sum / n, max);

    free(r);                              /* give the memory back */
    r = NULL;
    return 0;
}
```

### Example 2: Functions that create data on the heap  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int *make_range(int start, int count)          /* the caller must free the result */
{
    int *a = malloc(count * sizeof *a);
    if (a == NULL) return NULL;
    for (int i = 0; i < count; i++) a[i] = start + i;
    return a;
}

char *join(const char *a, const char *b)       /* returns a new string */
{
    size_t len = strlen(a) + strlen(b) + 1;
    char *s = malloc(len);
    if (s == NULL) return NULL;
    snprintf(s, len, "%s%s", a, b);
    return s;
}

char *duplicate(const char *s)                 /* like POSIX strdup */
{
    char *copy = malloc(strlen(s) + 1);
    if (copy) strcpy(copy, s);
    return copy;
}

int main(void)
{
    int *r = make_range(100, 5);
    if (r) {
        for (int i = 0; i < 5; i++) printf("%d ", r[i]);
        printf("\n");
        free(r);
    }

    char *full = join("Smart ", "Grid");
    char *copy = duplicate(full);
    if (full && copy) {
        copy[0] = 's';
        printf("%s / %s\n", full, copy);
    }
    free(full);
    free(copy);
    return 0;
}
```

### Example 3: Stack memory vs. heap memory  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <stdlib.h>

int global_counter = 0;              /* data segment */

int main(void)
{
    int local = 5;                    /* stack */
    int *heap = malloc(sizeof *heap); /* heap */
    if (!heap) return 1;
    *heap = 10;

    printf("address of a function (code) : %p\n", (void *)main);
    printf("address of a global (data)   : %p\n", (void *)&global_counter);
    printf("address on the heap          : %p\n", (void *)heap);
    printf("address on the stack         : %p\n", (void *)&local);

    /* A big array should go on the heap, not the stack */
    size_t big = 50 * 1000 * 1000;   /* 50 million bytes */
    char *buffer = malloc(big);
    if (buffer) {
        buffer[big - 1] = 'x';
        printf("allocated %zu MB on the heap without problems\n", big / 1000000);
        free(buffer);
    }
    free(heap);
    return 0;
}
```

## Practice

1. Read n and allocate an array of n ints; fill it with squares and print it.
2. Write `double *copy_array(const double *a, int n)` that returns a new copy.
3. Write a function that returns a new string with a string reversed.
4. Allocate memory in a loop without freeing it and watch the program's memory in Task Manager / `top`.

---

[⬅ Day 063](../Day-063-void-Pointers-const-Pointers-and-Common-Pointer-Bugs/README.md) · [🏠 Home](../README.md) · [Day 065 ➡](../Day-065-calloc-realloc-and-Growing-Arrays/README.md)
