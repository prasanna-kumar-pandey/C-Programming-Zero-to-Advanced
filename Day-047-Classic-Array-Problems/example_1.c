/* Day 047 · Classic Array Problems
 * Second largest, remove duplicates and rotate
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>
#include <limits.h>

void reverse(int a[], int lo, int hi)
{
    while (lo < hi) { int t = a[lo]; a[lo++] = a[hi]; a[hi--] = t; }
}

int main(void)
{
    int a[] = {12, 35, 1, 10, 34, 35};
    int first = INT_MIN, second = INT_MIN;
    for (int i = 0; i < 6; i++) {
        if (a[i] > first) { second = first; first = a[i]; }
        else if (a[i] > second && a[i] != first) second = a[i];
    }
    printf("largest %d, second largest %d\n", first, second);

    int s[] = {1, 1, 2, 3, 3, 3, 4, 5, 5};
    int n = 9, w = 1;                          /* w = next write position */
    for (int r = 1; r < n; r++)
        if (s[r] != s[w - 1]) s[w++] = s[r];
    printf("without duplicates (%d):", w);
    for (int i = 0; i < w; i++) printf(" %d", s[i]);

    int r[] = {1, 2, 3, 4, 5, 6, 7};
    int k = 3, m = 7;                          /* rotate right by 3 */
    reverse(r, 0, m - 1);
    reverse(r, 0, k - 1);
    reverse(r, k, m - 1);
    printf("\nrotated right by 3:");
    for (int i = 0; i < m; i++) printf(" %d", r[i]);
    printf("\n");
    return 0;
}
