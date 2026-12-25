/* Day 044 · Searching: Linear Search and Binary Search
 * First occurrence, insertion position and bisection for a root
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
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
