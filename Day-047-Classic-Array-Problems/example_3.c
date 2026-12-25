/* Day 047 · Classic Array Problems
 * Missing number, majority element and leaders
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

int main(void)
{
    int a[] = {1, 2, 4, 6, 3, 7, 8};          /* numbers 1..8 with one missing */
    int n = 8, sum = 0;
    for (int i = 0; i < n - 1; i++) sum += a[i];
    printf("Missing number: %d\n", n * (n + 1) / 2 - sum);

    int votes[] = {2, 2, 1, 1, 2, 2, 3, 2};   /* Boyer-Moore voting */
    int candidate = 0, count = 0;
    for (int i = 0; i < 8; i++) {
        if (count == 0) candidate = votes[i];
        count += (votes[i] == candidate) ? 1 : -1;
    }
    int occurrences = 0;
    for (int i = 0; i < 8; i++) if (votes[i] == candidate) occurrences++;
    if (occurrences > 8 / 2) printf("Majority element: %d (%d of 8)\n", candidate, occurrences);

    int b[] = {16, 17, 4, 3, 5, 2};
    int m = 6, max_right = b[m - 1];
    printf("Leaders (from the right): %d", max_right);
    for (int i = m - 2; i >= 0; i--)
        if (b[i] > max_right) { max_right = b[i]; printf(" %d", b[i]); }
    printf("\n");
    return 0;
}
