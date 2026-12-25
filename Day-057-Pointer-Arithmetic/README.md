# Day 057 · Pointer Arithmetic

_Pointers_

## Adding to a pointer moves it by whole elements
If `p` points to an `int` (4 bytes) at address 1000:
| Expression | Address | Meaning |
|------------|---------|---------|
| `p + 1` | 1004 | the next int |
| `p + 3` | 1012 | three ints ahead |
| `p - 1` | 996 | the previous int |
For a `double *` (8 bytes) `p + 1` adds 8; for a `char *`, 1. The compiler multiplies by `sizeof(*p)`.

## Allowed operations
| Operation | Result |
|-----------|--------|
| `p + n`, `p - n`, `p++`, `p--`, `p += n` | a pointer |
| `p2 - p1` (same array) | number of **elements** between them (type `ptrdiff_t`, `%td`) |
| `p1 < p2`, `==`, `!=` (same array) | comparison |
| `p1 + p2`, `p * 2`, `p / 2` | **not allowed** |

## Stay inside the array
Pointer arithmetic is valid only within an array (and one position past its end, which may be compared but not dereferenced). Going outside is undefined behaviour.

## Precedence: *p++ vs (*p)++
| Expression | Does |
|------------|------|
| `*p++` | use `*p`, then move p to the next element |
| `(*p)++` | increment the value p points to |
| `*++p` | move p first, then use the new `*p` |
| `++*p` | increment the value, then use it |

## Examples

### Example 1: Moving a pointer through an array  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

int main(void)
{
    int a[5] = {10, 20, 30, 40, 50};
    int *p = a;                          /* same as &a[0] */

    for (int i = 0; i < 5; i++)
        printf("p + %d = %p, *(p + %d) = %d\n", i, (void *)(p + i), i, *(p + i));

    double d[3] = {1.5, 2.5, 3.5};
    double *q = d;
    printf("\nint pointer step: %td bytes, double pointer step: %td bytes\n",
           (char *)(p + 1) - (char *)p, (char *)(q + 1) - (char *)q);

    int *end = a + 5;                    /* one past the last element: may be compared, not dereferenced */
    printf("elements between a and end: %td\n", end - a);
    return 0;
}
```

### Example 2: *p++, (*p)++ and walking with two pointers  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int main(void)
{
    int a[] = {1, 2, 3, 4};
    int *p = a;

    int x = *p++;          /* x = 1, p now at a[1] */
    printf("x = *p++   -> x = %d, now *p = %d\n", x, *p);
    int y = (*p)++;        /* y = 2, a[1] becomes 3 */
    printf("y = (*p)++ -> y = %d, a[1] = %d\n", y, a[1]);
    int z = *++p;          /* p moves to a[2], z = 3 */
    printf("z = *++p   -> z = %d\n", z);

    /* reverse an array with two pointers moving towards each other */
    int b[] = {11, 22, 33, 44, 55, 66};
    int *left = b, *right = b + 5;
    while (left < right) {
        int t = *left; *left = *right; *right = t;
        left++;
        right--;
    }
    printf("reversed:");
    for (int *it = b; it < b + 6; it++) printf(" %d", *it);
    printf("\n");
    return 0;
}
```

### Example 3: Sum, max and search using only pointers  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

int sum(const int *begin, const int *end)
{
    int s = 0;
    while (begin < end)
        s += *begin++;
    return s;
}

const int *find_max(const int *p, int n)
{
    const int *best = p;
    for (const int *q = p + 1; q < p + n; q++)
        if (*q > *best) best = q;
    return best;
}

int main(void)
{
    int load[] = {42, 38, 55, 61, 47, 29};
    int n = 6;
    printf("sum = %d\n", sum(load, load + n));
    const int *m = find_max(load, n);
    printf("max = %d at index %td\n", *m, m - load);   /* pointer difference = index */
    return 0;
}
```

## Practice

1. Print an array in reverse using only a pointer (no index).
2. Count the elements greater than the average with pointer arithmetic.
3. Write `int *find(int *begin, int *end, int key)` that returns a pointer to the key or `end`.
4. Predict: `int a[] = {5, 6, 7}; int *p = a; printf("%d %d", *p++, *p);` — why is this risky?

---

[⬅ Day 056](../Day-056-Pointers-Addresses-and/README.md) · [🏠 Home](../README.md) · [Day 058 ➡](../Day-058-Pointers-and-Arrays/README.md)
