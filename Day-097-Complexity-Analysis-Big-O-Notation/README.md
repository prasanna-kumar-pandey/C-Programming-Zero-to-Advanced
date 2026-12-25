# Day 097 · Complexity Analysis: Big-O Notation

_Data Structures in C_

## Why analyse algorithms?
Two programs can give the same answer while one takes a millisecond and the other an hour. **Time complexity** describes how the running time **grows with the input size n**; **space complexity** describes the extra memory.

## Big-O: the growth rate (worst case, constants ignored)
| Big-O | Name | Example | n = 1,000,000 → steps |
|-------|------|---------|----------------------|
| O(1) | constant | array access `a[i]`, push on a stack | 1 |
| O(log n) | logarithmic | binary search, BST search (balanced) | 20 |
| O(n) | linear | linear search, sum of an array | 10⁶ |
| O(n log n) | linearithmic | merge sort, heap sort, qsort | 2 × 10⁷ |
| O(n²) | quadratic | bubble sort, comparing all pairs | 10¹² |
| O(2ⁿ) | exponential | naive Fibonacci, all subsets | impossible |

## Rules for finding Big-O
1. Simple statements: O(1).
2. A loop running n times: O(n) × the cost of the body.
3. Nested loops: multiply (n × n = n²).
4. Consecutive parts: add, keep the biggest (O(n) + O(n²) = O(n²)).
5. Halving the problem each step: O(log n).
6. Drop constants: O(3n + 5) = O(n).

## Best, average, worst case
Linear search: best O(1) (first element), worst O(n). Quick sort: average O(n log n), worst O(n²). Big-O usually means the **worst case**; Ω (omega) gives a lower bound, Θ (theta) a tight bound.

## Choosing a data structure
| Structure | Access | Search | Insert | Delete |
|-----------|--------|--------|--------|--------|
| Array | O(1) | O(n) (O(log n) if sorted) | O(n) | O(n) |
| Linked list | O(n) | O(n) | O(1) at the head | O(1) with a pointer to the node |
| Stack / Queue | top/front O(1) | – | O(1) | O(1) |
| BST (balanced) | – | O(log n) | O(log n) | O(log n) |
| Heap | min/max O(1) | O(n) | O(log n) | O(log n) |
| Hash table | – | O(1) average | O(1) average | O(1) average |

## Examples

### Example 1: Counting the steps of O(n), O(n log n) and O(n^2) code  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

int main(void)
{
    int sizes[] = {10, 100, 1000, 10000};
    printf("%8s %12s %14s %14s\n", "n", "O(n)", "O(n log n)", "O(n^2)");
    for (int k = 0; k < 4; k++) {
        int n = sizes[k];
        long long linear = 0, nlogn = 0, quadratic = 0;

        for (int i = 0; i < n; i++) linear++;                    /* one loop */

        for (int i = 0; i < n; i++)                              /* loop x halving loop */
            for (int j = n; j > 1; j /= 2) nlogn++;

        for (int i = 0; i < n; i++)                              /* two nested loops */
            for (int j = 0; j < n; j++) quadratic++;

        printf("%8d %12lld %14lld %14lld\n", n, linear, nlogn, quadratic);
    }
    return 0;
}
```

### Example 2: Same problem, three complexities: does an array contain a duplicate?  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <stdlib.h>

int dup_quadratic(const int *a, int n)            /* O(n^2): compare all pairs */
{
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (a[i] == a[j]) return 1;
    return 0;
}

int cmp(const void *x, const void *y) { int a = *(const int *)x, b = *(const int *)y; return (a > b) - (a < b); }

int dup_sorting(int *a, int n)                    /* O(n log n): sort, then check neighbours */
{
    qsort(a, n, sizeof *a, cmp);
    for (int i = 1; i < n; i++)
        if (a[i] == a[i - 1]) return 1;
    return 0;
}

int dup_counting(const int *a, int n, int max)    /* O(n + max): needs small values */
{
    char *seen = calloc(max + 1, 1);
    if (!seen) return -1;
    int found = 0;
    for (int i = 0; i < n && !found; i++) {
        if (seen[a[i]]) found = 1;
        seen[a[i]] = 1;
    }
    free(seen);
    return found;
}

int main(void)
{
    int a[] = {42, 7, 19, 88, 3, 56, 19, 71};
    int b[8];
    for (int i = 0; i < 8; i++) b[i] = a[i];
    printf("quadratic: %d, sorting: %d, counting: %d\n",
           dup_quadratic(a, 8), dup_sorting(b, 8), dup_counting(a, 8, 100));
    return 0;
}
```

## Practice

1. Give the Big-O of: a loop from 1 to n with `i *= 3`; two separate loops of n; a loop of n inside a loop of log n.
2. Measure the time of the three duplicate checks for n = 50,000 random numbers.
3. What is the space complexity of merge sort? Of the counting method?
4. Explain why binary search is O(log n).

---

[⬅ Day 096](../Day-096-Introduction-to-Multithreading-with-pthreads/README.md) · [🏠 Home](../README.md) · [Day 098 ➡](../Day-098-Singly-Linked-Lists-Creating-Inserting-and-Traversing/README.md)
