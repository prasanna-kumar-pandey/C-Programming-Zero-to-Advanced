/* Day 097 · Complexity Analysis: Big-O Notation
 * Counting the steps of O(n), O(n log n) and O(n^2) code
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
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
