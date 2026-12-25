/* Day 044 · Searching: Linear Search and Binary Search
 * Binary search: iterative and recursive
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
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
