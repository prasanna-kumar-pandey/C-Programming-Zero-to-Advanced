# Day 040 · Array Operations: Traverse, Max, Min, Reverse, Insert and Delete

_Arrays_

## Basic operations
| Operation | Idea | Time |
|-----------|------|------|
| Traverse | loop over all elements | O(n) |
| Sum / average | accumulate | O(n) |
| Max / min | assume the first is the answer, compare with the rest | O(n) |
| Reverse in place | swap a[i] with a[n−1−i] for the first half | O(n) |
| Insert at position | shift elements to the right, then put the new value | O(n) |
| Delete at position | shift elements to the left | O(n) |
| Access by index | a[i] | O(1) |

## Fixed size
A C array cannot grow. To support insertion, declare a **capacity** (`int a[100]`) and keep a separate **count** of used elements (`int n`). For a growing array use `malloc`/`realloc` (Dynamic Memory phase).

## Examples

### Example 1: Sum, average, max, min and their positions  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

int main(void)
{
    double load_kw[] = {42.5, 38.0, 55.2, 61.8, 47.3, 29.9, 58.1};
    int n = sizeof load_kw / sizeof load_kw[0];

    double sum = 0, max = load_kw[0], min = load_kw[0];
    int max_at = 0, min_at = 0;
    for (int i = 0; i < n; i++) {
        sum += load_kw[i];
        if (load_kw[i] > max) { max = load_kw[i]; max_at = i; }
        if (load_kw[i] < min) { min = load_kw[i]; min_at = i; }
    }
    double avg = sum / n;
    printf("Hourly load: total %.1f kWh, average %.2f kW\n", sum, avg);
    printf("Peak %.1f kW at hour %d, minimum %.1f kW at hour %d\n", max, max_at, min, min_at);
    printf("Load factor = average / peak = %.3f\n", avg / max);

    int above = 0;
    for (int i = 0; i < n; i++)
        if (load_kw[i] > avg) above++;
    printf("%d hours were above average\n", above);
    return 0;
}
```

### Example 2: Reverse, insert and delete  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

void print(const int a[], int n)
{
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("(n = %d)\n", n);
}

int main(void)
{
    int a[20] = {10, 20, 30, 40, 50};      /* capacity 20, 5 used */
    int n = 5;
    print(a, n);

    for (int i = 0; i < n / 2; i++) {      /* reverse in place */
        int t = a[i];
        a[i] = a[n - 1 - i];
        a[n - 1 - i] = t;
    }
    printf("reversed : "); print(a, n);

    int pos = 2, value = 99;               /* insert 99 at index 2 */
    for (int i = n; i > pos; i--)
        a[i] = a[i - 1];                   /* shift right, starting from the end */
    a[pos] = value;
    n++;
    printf("inserted : "); print(a, n);

    pos = 0;                               /* delete index 0 */
    for (int i = pos; i < n - 1; i++)
        a[i] = a[i + 1];                   /* shift left */
    n--;
    printf("deleted  : "); print(a, n);
    return 0;
}
```

### Example 3: Copy, compare, and count even/odd/positive/negative  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <string.h>

int main(void)
{
    int src[8] = {4, -7, 0, 12, -3, 9, 8, -1};
    int copy[8];

    for (int i = 0; i < 8; i++)            /* copy with a loop ... */
        copy[i] = src[i];
    int copy2[8];
    memcpy(copy2, src, sizeof src);        /* ... or with memcpy */

    int same = 1;
    for (int i = 0; i < 8; i++)
        if (copy[i] != src[i]) { same = 0; break; }
    printf("copies equal: %d, memcmp says: %d\n", same, memcmp(copy2, src, sizeof src) == 0);

    int even = 0, odd = 0, pos = 0, neg = 0, zero = 0;
    for (int i = 0; i < 8; i++) {
        if (src[i] % 2 == 0) even++; else odd++;
        if (src[i] > 0) pos++; else if (src[i] < 0) neg++; else zero++;
    }
    printf("even %d, odd %d, positive %d, negative %d, zero %d\n", even, odd, pos, neg, zero);
    return 0;
}
```

## Practice

1. Find the second largest element in one pass.
2. Delete all occurrences of a given value from an array.
3. Insert a value into a sorted array so that it stays sorted.
4. Move all zeros of an array to the end, keeping the order of the others.

---

[⬅ Day 039](../Day-039-Arrays-Declaration-Initialization-and-Indexing/README.md) · [🏠 Home](../README.md) · [Day 041 ➡](../Day-041-Arrays-and-Functions/README.md)
