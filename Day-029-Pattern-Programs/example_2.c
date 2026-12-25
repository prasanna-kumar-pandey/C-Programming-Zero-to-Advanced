/* Day 029 · Pattern Programs
 * Number patterns: Floyd's triangle and Pascal's triangle
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

int main(void)
{
    int n = 5;

    printf("Number triangle:\n");
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) printf("%d ", j);
        putchar('\n');
    }

    printf("\nFloyd's triangle:\n");
    int num = 1;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) printf("%3d", num++);
        putchar('\n');
    }

    printf("\nPascal's triangle:\n");
    for (int i = 0; i < n + 1; i++) {
        for (int s = 0; s < n - i; s++) printf("  ");
        int c = 1;                              /* C(i, 0) = 1 */
        for (int j = 0; j <= i; j++) {
            printf("%4d", c);
            c = c * (i - j) / (j + 1);          /* C(i, j+1) from C(i, j) */
        }
        putchar('\n');
    }

    printf("\n0-1 triangle:\n");
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) printf("%d ", (i + j) % 2);
        putchar('\n');
    }
    return 0;
}
