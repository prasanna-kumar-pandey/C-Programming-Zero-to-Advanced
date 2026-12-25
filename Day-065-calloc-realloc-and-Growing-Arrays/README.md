# Day 065 · calloc, realloc and Growing Arrays

_Dynamic Memory_

## calloc
`int *a = calloc(n, sizeof *a);` — allocates n elements and **sets all bytes to zero**. Also checks the multiplication for overflow.

## realloc
`p = realloc(p, new_size)` — changes the size of an allocated block:
- keeps the old contents (up to the smaller size),
- may **move** the block to a new address (the old pointer becomes invalid),
- returns NULL on failure **and the old block is still valid**.

Never write `p = realloc(p, n)` directly: on failure you lose the old pointer (leak). Use a temporary:
```c
int *tmp = realloc(a, new_cap * sizeof *a);
if (tmp == NULL) { /* handle error, a is still valid */ }
else a = tmp;
```
`realloc(NULL, n)` works like `malloc(n)`.

## Dynamic array (vector) pattern
Keep `data`, `size` (used) and `capacity` (allocated). When `size == capacity`, **double** the capacity with realloc. Doubling makes adding n elements O(n) in total (amortized O(1) per element). This is how C++ `vector`, Python `list` and Java `ArrayList` work.

## Examples

### Example 1: malloc vs. calloc and a safe realloc  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *c = calloc(5, sizeof *c);           /* all zeros */
    if (!c) return 1;
    printf("calloc:");
    for (int i = 0; i < 5; i++) printf(" %d", c[i]);
    printf("\n");

    for (int i = 0; i < 5; i++) c[i] = (i + 1) * 10;

    int *tmp = realloc(c, 8 * sizeof *c);    /* grow to 8 */
    if (tmp == NULL) {
        free(c);                             /* the old block is still ours */
        return 1;
    }
    c = tmp;
    for (int i = 5; i < 8; i++) c[i] = 0;    /* new elements are NOT initialized */
    printf("after realloc to 8:");
    for (int i = 0; i < 8; i++) printf(" %d", c[i]);
    printf("\n");

    tmp = realloc(c, 3 * sizeof *c);         /* shrink to 3 */
    if (tmp) c = tmp;
    printf("after shrinking to 3:");
    for (int i = 0; i < 3; i++) printf(" %d", c[i]);
    printf("\n");
    free(c);
    return 0;
}
```

### Example 2: A growing array: read numbers until the end of input  ([`example_2.c`](example_2.c))

```c
// Input: 230 231 229 232 228 230 233 229 231 230 227 234
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int size = 0, capacity = 2;
    double *data = malloc(capacity * sizeof *data);
    if (!data) return 1;

    double value;
    while (scanf("%lf", &value) == 1) {
        if (size == capacity) {                       /* full: double the capacity */
            capacity *= 2;
            double *tmp = realloc(data, capacity * sizeof *data);
            if (!tmp) { free(data); return 1; }
            data = tmp;
            printf("grew to capacity %d\n", capacity);
        }
        data[size++] = value;
    }

    double sum = 0;
    for (int i = 0; i < size; i++) sum += data[i];
    printf("%d values read, average %.2f\n", size, sum / size);
    free(data);
    return 0;
}
```

### Example 3: A reusable dynamic array module  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
    size_t size;
    size_t capacity;
} IntVec;

int vec_push(IntVec *v, int x)
{
    if (v->size == v->capacity) {
        size_t cap = v->capacity ? v->capacity * 2 : 4;
        int *tmp = realloc(v->data, cap * sizeof *tmp);
        if (!tmp) return 0;
        v->data = tmp;
        v->capacity = cap;
    }
    v->data[v->size++] = x;
    return 1;
}

void vec_free(IntVec *v)
{
    free(v->data);
    v->data = NULL;
    v->size = v->capacity = 0;
}

int main(void)
{
    IntVec primes = {NULL, 0, 0};
    for (int n = 2; primes.size < 25; n++) {
        int is_prime = 1;
        for (size_t i = 0; i < primes.size && primes.data[i] * primes.data[i] <= n; i++)
            if (n % primes.data[i] == 0) { is_prime = 0; break; }
        if (is_prime && !vec_push(&primes, n)) break;
    }
    printf("%zu primes (capacity %zu):", primes.size, primes.capacity);
    for (size_t i = 0; i < primes.size; i++) printf(" %d", primes.data[i]);
    printf("\n");
    vec_free(&primes);
    return 0;
}
```

## Practice

1. Read words until end of input into a growing array of strings (each word allocated with malloc).
2. Add `vec_pop`, `vec_get` and `vec_insert_at` to the IntVec module.
3. Why is `p = realloc(p, n)` dangerous? Show the fix.
4. Compare the number of realloc calls when growing by +1 and when doubling, for 1,000,000 elements.

---

[⬅ Day 064](../Day-064-Dynamic-Memory-malloc-and-free/README.md) · [🏠 Home](../README.md) · [Day 066 ➡](../Day-066-Dynamic-2D-Arrays-and-Arrays-of-Strings/README.md)
