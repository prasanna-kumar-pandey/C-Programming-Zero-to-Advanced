/* Day 046 · Sorting II: Merge Sort, Quick Sort, Counting Sort and qsort
 * Merge sort
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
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
