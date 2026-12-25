# Day 044 · Searching: Linear Search and Binary Search

_Arrays_

## Linear search
Check elements one by one until the key is found. Works on **any** array (sorted or not). Time: **O(n)**.

## Binary search
Works only on a **sorted** array. Compare the key with the middle element:
- equal → found,
- smaller → search the left half,
- larger → search the right half.
Each step halves the range: time **O(log n)**. For 1,000,000 elements: at most 20 comparisons instead of 1,000,000.

```c
int lo = 0, hi = n - 1;
while (lo <= hi) {
    int mid = lo + (hi - lo) / 2;      // avoids overflow of (lo + hi)
    if (a[mid] == key) return mid;
    if (a[mid] < key) lo = mid + 1;
    else              hi = mid - 1;
}
return -1;                             // not found
```

## Variants
First/last occurrence of a repeated value, insertion position (lower bound), search in a rotated array, searching on the answer (e.g. square root by bisection). The C library has `bsearch()` in stdlib.h.

## Examples

### Example 1: Linear search: all occurrences and the count of comparisons  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

int linear_search(const int a[], int n, int key, int *comparisons)
{
    *comparisons = 0;
    for (int i = 0; i < n; i++) {
        (*comparisons)++;
        if (a[i] == key) return i;
    }
    return -1;
}

int main(void)
{
    int roll[] = {41, 17, 63, 8, 29, 63, 55, 12};
    int n = sizeof roll / sizeof roll[0];
    int keys[] = {29, 63, 100};

    for (int k = 0; k < 3; k++) {
        int comps;
        int pos = linear_search(roll, n, keys[k], &comps);
        if (pos >= 0) printf("%d found at index %d after %d comparisons\n", keys[k], pos, comps);
        else          printf("%d not found (%d comparisons)\n", keys[k], comps);
    }

    printf("All positions of 63:");
    for (int i = 0; i < n; i++)
        if (roll[i] == 63) printf(" %d", i);
    printf("\n");
    return 0;
}
```

### Example 2: Binary search: iterative and recursive  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int binary_search(const int a[], int n, int key)
{
    int lo = 0, hi = n - 1, steps = 0;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        steps++;
        printf("  step %d: look at a[%d] = %d\n", steps, mid, a[mid]);
        if (a[mid] == key) return mid;
        if (a[mid] < key) lo = mid + 1;
        else              hi = mid - 1;
    }
    return -1;
}

int binary_search_rec(const int a[], int lo, int hi, int key)
{
    if (lo > hi) return -1;
    int mid = lo + (hi - lo) / 2;
    if (a[mid] == key) return mid;
    return a[mid] < key ? binary_search_rec(a, mid + 1, hi, key)
                        : binary_search_rec(a, lo, mid - 1, key);
}

int main(void)
{
    int a[] = {3, 8, 15, 21, 27, 34, 42, 56, 61, 77, 85, 93};
    int n = sizeof a / sizeof a[0];

    printf("Searching 61:\n");
    printf("index = %d\n", binary_search(a, n, 61));
    printf("Searching 20:\n");
    printf("index = %d\n", binary_search(a, n, 20));
    printf("Recursive search for 85: index %d\n", binary_search_rec(a, 0, n - 1, 85));
    return 0;
}
```

### Example 3: First occurrence, insertion position and bisection for a root  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

int first_occurrence(const int a[], int n, int key)
{
    int lo = 0, hi = n - 1, ans = -1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == key) { ans = mid; hi = mid - 1; }   /* keep searching left */
        else if (a[mid] < key) lo = mid + 1;
        else hi = mid - 1;
    }
    return ans;
}

int lower_bound(const int a[], int n, int key)           /* first index with a[i] >= key */
{
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < key) lo = mid + 1; else hi = mid;
    }
    return lo;
}

int main(void)
{
    int a[] = {2, 4, 4, 4, 7, 9, 9, 12};
    int n = 8;
    printf("first 4 at %d, first 9 at %d\n", first_occurrence(a, n, 4), first_occurrence(a, n, 9));
    printf("10 would be inserted at index %d\n", lower_bound(a, n, 10));

    /* Bisection: solve x^3 - x - 2 = 0 between 1 and 2 */
    double lo = 1, hi = 2;
    for (int it = 0; it < 50; it++) {
        double mid = (lo + hi) / 2;
        if ((mid * mid * mid - mid - 2) > 0) hi = mid; else lo = mid;
    }
    printf("root of x^3 - x - 2 = %.10f\n", (lo + hi) / 2);
    printf("check: %.10f^3 - %.10f - 2 = %.2e\n", lo, lo, lo * lo * lo - lo - 2);
    return 0;
}
```

## Practice

1. Count how many times a key appears in a sorted array using two binary searches (first and last occurrence).
2. Find the square root of a number to 6 decimal places with binary search.
3. Search in a sorted array that was rotated (e.g. 30 40 50 10 20).
4. How many comparisons does binary search need at most for 1,000,000 elements? Why?

---

[⬅ Day 043](../Day-043-Matrix-Operations/README.md) · [🏠 Home](../README.md) · [Day 045 ➡](../Day-045-Sorting-I-Bubble-Sort-Selection-Sort-and-Insertion-Sort/README.md)
