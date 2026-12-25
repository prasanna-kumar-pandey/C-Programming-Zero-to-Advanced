/* Day 024 · The while Loop
 * Counting, summing and a multiplication table
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
// Input: 7
#include <stdio.h>

int main(void)
{
    int i = 1;
    while (i <= 5) {
        printf("%d ", i);
        i++;
    }
    printf("\n");

    int n = 100, sum = 0, k = 1;
    while (k <= n) {
        sum += k;
        k++;
    }
    printf("Sum of 1..%d = %d (formula: %d)\n", n, sum, n * (n + 1) / 2);

    int t;
    printf("Table of: ");
    scanf("%d", &t);
    printf("\n");
    int j = 1;
    while (j <= 10) {
        printf("%2d x %2d = %3d\n", t, j, t * j);
        j++;
    }
    return 0;
}
