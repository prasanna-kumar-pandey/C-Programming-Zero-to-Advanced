# Day 061 · Pointers to Pointers, Arrays of Pointers and Pointers to Arrays

_Pointers_

## Pointer to pointer
```c
int x = 5;
int *p = &x;
int **pp = &p;      // pp holds the address of p
**pp = 10;          // changes x
```
Uses: a function that must **change a pointer** of the caller (e.g. allocate memory for it), arrays of strings (`char **argv`), dynamic 2D arrays.

## Array of pointers vs. pointer to an array
| Declaration | Meaning |
|-------------|---------|
| `int *ap[3];` | **array of 3 pointers** to int |
| `int (*pa)[3];` | **pointer to an array** of 3 ints |
| `int **pp;` | pointer to pointer to int |

Read declarations from the name outwards: `[]` and `()` bind tighter than `*`, so parentheses change the meaning.

## 2D arrays and pointers
For `int m[3][4]`, `m` decays to `int (*)[4]` (pointer to a row of 4 ints). `m[i][j]` = `*(*(m + i) + j)`. That is why a function receiving a 2D array must know the number of columns.

## Reading complicated declarations
`char *(*f)(int)` — f is a pointer to a function taking int and returning char *. Tools like cdecl.org translate them to English.

## Examples

### Example 1: Pointer to pointer  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

void point_to_bigger(int **pp, int *a, int *b)     /* changes the CALLER's pointer */
{
    *pp = (*a > *b) ? a : b;
}

int main(void)
{
    int x = 5;
    int *p = &x;
    int **pp = &p;

    printf("x = %d, *p = %d, **pp = %d\n", x, *p, **pp);
    **pp = 10;
    printf("after **pp = 10, x = %d\n", x);
    printf("pp = %p, *pp = %p (= p), &x = %p\n", (void *)pp, (void *)*pp, (void *)&x);

    int a = 70, b = 95;
    int *winner = NULL;
    point_to_bigger(&winner, &a, &b);
    printf("winner points to %d\n", *winner);
    return 0;
}
```

### Example 2: Array of pointers: a jagged table  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int main(void)
{
    int week1[] = {3, 5, 2};
    int week2[] = {7, 1, 4, 6, 2};
    int week3[] = {8};
    int *weeks[3] = {week1, week2, week3};       /* array of pointers */
    int sizes[3] = {3, 5, 1};

    for (int w = 0; w < 3; w++) {
        printf("week %d:", w + 1);
        for (int d = 0; d < sizes[w]; d++)
            printf(" %d", weeks[w][d]);          /* weeks[w] is an int*, so [d] works */
        printf("\n");
    }

    int a = 1, b = 2, c = 3;
    int *ptrs[] = {&a, &b, &c};
    for (int i = 0; i < 3; i++) *ptrs[i] *= 10;
    printf("a = %d, b = %d, c = %d\n", a, b, c);
    return 0;
}
```

### Example 3: Pointer to an array and 2D arrays as pointers  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

int main(void)
{
    int m[3][4] = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}};
    int (*row)[4] = m;                    /* pointer to an array of 4 ints */

    printf("m[1][2] = %d, *(*(m + 1) + 2) = %d, row[1][2] = %d\n", m[1][2], *(*(m + 1) + 2), row[1][2]);
    printf("sizeof *row = %zu bytes (one whole row)\n", sizeof *row);

    for (int (*r)[4] = m; r < m + 3; r++) {          /* move row by row */
        int sum = 0;
        for (int *e = *r; e < *r + 4; e++) sum += *e; /* move element by element */
        printf("row %td sum = %d\n", r - m, sum);
    }
    return 0;
}
```

## Practice

1. Write `void set_to_null(int **pp)` and show that the caller's pointer becomes NULL.
2. Create an array of pointers to 5 strings and print them in reverse order.
3. Use a pointer to an array to print a 3×3 matrix.
4. Explain: `int *a[5]`, `int (*a)[5]`, `int **a`.

---

[⬅ Day 060](../Day-060-Pointers-and-Strings/README.md) · [🏠 Home](../README.md) · [Day 062 ➡](../Day-062-Function-Pointers-and-Callbacks/README.md)
