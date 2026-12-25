# Day 046 · Sorting II: Merge Sort, Quick Sort, Counting Sort and qsort

_Arrays_

## Faster sorting: O(n log n)
| Algorithm | Idea | Average | Worst | Extra memory | Stable |
|-----------|------|---------|-------|--------------|--------|
| **Merge sort** | split in halves, sort each recursively, **merge** the sorted halves | O(n log n) | O(n log n) | O(n) | yes |
| **Quick sort** | choose a **pivot**, partition into smaller / larger, sort each part recursively | O(n log n) | O(n²) (bad pivots) | O(log n) stack | no |
| **Counting sort** | count each value (small integer range k) | O(n + k) | O(n + k) | O(k) | yes |
| Heap sort | build a heap, extract the max repeatedly (Data Structures phase) | O(n log n) | O(n log n) | O(1) | no |

For 1 million elements: n² = 10¹² steps (hours), n log n ≈ 2 × 10⁷ (milliseconds).

## qsort: the library sort
```c
#include <stdlib.h>
int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);          // negative, 0 or positive
}
qsort(arr, n, sizeof arr[0], cmp_int);
```
It works on any type thanks to `void *` and a **comparison function** (function pointers are explained in the Pointers phase). Avoid `return x - y;` in comparators: it can overflow.

## Examples

### Example 1: Merge sort  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

void merge(int a[], int lo, int mid, int hi, int tmp[])
{
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi)
        tmp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];   /* <= keeps it stable */
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= hi)  tmp[k++] = a[j++];
    for (k = lo; k <= hi; k++) a[k] = tmp[k];
}

void merge_sort(int a[], int lo, int hi, int tmp[])
{
    if (lo >= hi) return;                  /* 0 or 1 element: already sorted */
    int mid = lo + (hi - lo) / 2;
    merge_sort(a, lo, mid, tmp);
    merge_sort(a, mid + 1, hi, tmp);
    merge(a, lo, mid, hi, tmp);
}

int main(void)
{
    int a[] = {38, 27, 43, 3, 9, 82, 10, 27, 1};
    int n = sizeof a / sizeof a[0];
    int tmp[9];
    merge_sort(a, 0, n - 1, tmp);
    printf("merge sorted:");
    for (int i = 0; i < n; i++) printf(" %d", a[i]);
    printf("\n");
    return 0;
}
```

### Example 2: Quick sort (Lomuto partition) and counting sort  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

void swap(int *x, int *y) { int t = *x; *x = *y; *y = t; }

int partition(int a[], int lo, int hi)
{
    int mid = lo + (hi - lo) / 2;          /* middle element as pivot avoids the worst case on sorted input */
    swap(&a[mid], &a[hi]);
    int pivot = a[hi], i = lo;
    for (int j = lo; j < hi; j++)
        if (a[j] < pivot)
            swap(&a[i++], &a[j]);
    swap(&a[i], &a[hi]);                   /* pivot to its final place */
    return i;
}

void quick_sort(int a[], int lo, int hi)
{
    if (lo < hi) {
        int p = partition(a, lo, hi);
        quick_sort(a, lo, p - 1);
        quick_sort(a, p + 1, hi);
    }
}

void counting_sort(int a[], int n, int max_value)
{
    int count[101] = {0};                  /* values 0..100 */
    for (int i = 0; i < n; i++) count[a[i]]++;
    int k = 0;
    for (int v = 0; v <= max_value; v++)
        while (count[v]-- > 0) a[k++] = v;
}

int main(void)
{
    int a[] = {10, 80, 30, 90, 40, 50, 70, 30};
    int n = 8;
    quick_sort(a, 0, n - 1);
    printf("quick sorted   :");
    for (int i = 0; i < n; i++) printf(" %d", a[i]);

    int marks[] = {67, 45, 89, 45, 100, 0, 67, 72, 89, 45};
    counting_sort(marks, 10, 100);
    printf("\ncounting sorted:");
    for (int i = 0; i < 10; i++) printf(" %d", marks[i]);
    printf("\n");
    return 0;
}
```

### Example 3: qsort from the C library and a speed comparison  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int cmp_int(const void *a, const void *b)
{
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

int cmp_double_desc(const void *a, const void *b)
{
    double x = *(const double *)a, y = *(const double *)b;
    return (x < y) - (x > y);              /* reversed: descending */
}

#define N 20000

int main(void)
{
    double d[] = {3.3, 1.1, 9.9, 4.4, 7.7};
    qsort(d, 5, sizeof d[0], cmp_double_desc);
    printf("doubles descending:");
    for (int i = 0; i < 5; i++) printf(" %.1f", d[i]);
    printf("\n");

    static int a[N], b[N];
    srand(1);
    for (int i = 0; i < N; i++) a[i] = b[i] = rand();

    clock_t t0 = clock();
    for (int i = 1; i < N; i++) {          /* insertion sort: O(n^2) */
        int key = b[i], j = i - 1;
        while (j >= 0 && b[j] > key) { b[j + 1] = b[j]; j--; }
        b[j + 1] = key;
    }
    clock_t t1 = clock();
    qsort(a, N, sizeof a[0], cmp_int);     /* O(n log n) */
    clock_t t2 = clock();

    int same = 1;
    for (int i = 0; i < N; i++) if (a[i] != b[i]) same = 0;
    printf("%d numbers: insertion sort %.3f s, qsort %.3f s, same result: %d\n",
           N, (double)(t1 - t0) / CLOCKS_PER_SEC, (double)(t2 - t1) / CLOCKS_PER_SEC, same);
    return 0;
}
```

## Practice

1. Count the recursive calls of merge sort for n = 16.
2. Make quick sort choose the first element as pivot and run it on an already sorted array of 10,000 numbers. What happens?
3. Use `qsort` to sort an array of strings (hint: the comparator receives `const char **`).
4. Sort 1 million random numbers with qsort and measure the time.

---

[⬅ Day 045](../Day-045-Sorting-I-Bubble-Sort-Selection-Sort-and-Insertion-Sort/README.md) · [🏠 Home](../README.md) · [Day 047 ➡](../Day-047-Classic-Array-Problems/README.md)
