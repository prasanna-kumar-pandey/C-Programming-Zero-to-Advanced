/* Day 046 · Sorting II: Merge Sort, Quick Sort, Counting Sort and qsort
 * qsort from the C library and a speed comparison
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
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
