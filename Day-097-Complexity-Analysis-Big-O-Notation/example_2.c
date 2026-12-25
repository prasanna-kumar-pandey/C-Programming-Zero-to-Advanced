/* Day 097 · Complexity Analysis: Big-O Notation
 * Same problem, three complexities: does an array contain a duplicate?
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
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
