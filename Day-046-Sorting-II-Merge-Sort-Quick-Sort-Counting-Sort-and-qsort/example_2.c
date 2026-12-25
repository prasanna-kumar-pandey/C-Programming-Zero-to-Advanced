/* Day 046 · Sorting II: Merge Sort, Quick Sort, Counting Sort and qsort
 * Quick sort (Lomuto partition) and counting sort
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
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
