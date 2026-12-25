/* Day 047 · Classic Array Problems
 * Kadane's algorithm, prefix sums and two pointers
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

int main(void)
{
    int a[] = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    int n = 9;
    int best = a[0], current = a[0], start = 0, best_l = 0, best_r = 0;
    for (int i = 1; i < n; i++) {
        if (current + a[i] < a[i]) { current = a[i]; start = i; }
        else current += a[i];
        if (current > best) { best = current; best_l = start; best_r = i; }
    }
    printf("Maximum subarray sum = %d (indexes %d..%d)\n", best, best_l, best_r);

    int energy[] = {5, 3, 8, 6, 2, 7, 4, 9};          /* kWh per hour */
    int pre[9] = {0};
    for (int i = 0; i < 8; i++) pre[i + 1] = pre[i] + energy[i];
    printf("Energy from hour 2 to 5 = %d kWh (one subtraction)\n", pre[6] - pre[2]);

    int sorted[] = {1, 3, 4, 6, 8, 11, 15};
    int target = 14, lo = 0, hi = 6;
    while (lo < hi) {
        int sum = sorted[lo] + sorted[hi];
        if (sum == target) { printf("Pair with sum %d: %d + %d\n", target, sorted[lo], sorted[hi]); break; }
        if (sum < target) lo++; else hi--;
    }
    return 0;
}
