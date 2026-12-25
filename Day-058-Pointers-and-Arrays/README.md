# Day 058 · Pointers and Arrays

_Pointers_

## The array name decays to a pointer
In most expressions, an array name becomes a pointer to its **first element**: `a` means `&a[0]`.

| Index notation | Pointer notation |
|----------------|------------------|
| `a[i]` | `*(a + i)` |
| `&a[i]` | `a + i` |
| `p[i]` | `*(p + i)` (works for pointers too!) |

So `a[i]`, `*(a + i)`, `*(i + a)` and even `i[a]` are the same thing.

## But an array is not a pointer
| | `int a[5]` | `int *p` |
|---|---|---|
| `sizeof` | 20 (whole array) | 8 (pointer) |
| Can be assigned/incremented | **no** (`a++` is an error) | yes |
| `&a` | pointer to the whole array (`int (*)[5]`) | pointer to the pointer |
| Storage | holds the elements | holds an address |

Decay does **not** happen with `sizeof`, `&` and when initializing a char array with a string literal.

## Passing arrays
That is why a function receives a pointer: `void f(int a[])` = `void f(int *a)`.

## Examples

### Example 1: Four ways to access array elements  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

int main(void)
{
    int a[4] = {5, 10, 15, 20};
    int *p = a;

    for (int i = 0; i < 4; i++)
        printf("a[%d] = %2d, *(a+%d) = %2d, p[%d] = %2d, *(p+%d) = %2d\n",
               i, a[i], i, *(a + i), i, p[i], i, *(p + i));

    printf("2[a] = %d  (legal but confusing!)\n", 2[a]);
    printf("a = %p, &a[0] = %p\n", (void *)a, (void *)&a[0]);
    return 0;
}
```

### Example 2: An array is not a pointer: sizeof and &  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int main(void)
{
    int a[5] = {1, 2, 3, 4, 5};
    int *p = a;

    printf("sizeof a = %zu, sizeof p = %zu\n", sizeof a, sizeof p);
    printf("a       = %p\n", (void *)a);
    printf("&a      = %p (same address, different type)\n", (void *)&a);
    printf("a + 1   = %p (next int: +4 bytes)\n", (void *)(a + 1));
    printf("&a + 1  = %p (next whole array: +20 bytes)\n", (void *)(&a + 1));

    p++;            /* fine: p is a variable */
    /* a++;            error: an array name cannot be changed */
    printf("after p++, *p = %d\n", *p);
    return 0;
}
```

### Example 3: Pointer versions of array algorithms  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

void print(const int *p, int n)
{
    for (const int *end = p + n; p < end; p++)
        printf("%d ", *p);
    printf("\n");
}

void bubble_sort(int *a, int n)
{
    for (int *last = a + n - 1; last > a; last--)
        for (int *q = a; q < last; q++)
            if (*q > *(q + 1)) {
                int t = *q; *q = *(q + 1); *(q + 1) = t;
            }
}

int main(void)
{
    int marks[] = {72, 45, 91, 60, 83, 55};
    int n = sizeof marks / sizeof marks[0];
    print(marks, n);
    bubble_sort(marks, n);
    print(marks, n);
    print(marks + 2, 3);                 /* part of an array: elements 2..4 */
    return 0;
}
```

## Practice

1. Copy one array into another using two pointers.
2. Write `void fill(int *p, int n, int value)` using only pointer arithmetic.
3. Print the result of `&a[3] - &a[0]` and `(char *)&a[3] - (char *)&a[0]` for an int array. Explain.
4. Find the second smallest element using pointers.

---

[⬅ Day 057](../Day-057-Pointer-Arithmetic/README.md) · [🏠 Home](../README.md) · [Day 059 ➡](../Day-059-Pointers-and-Functions-Call-by-Reference/README.md)
