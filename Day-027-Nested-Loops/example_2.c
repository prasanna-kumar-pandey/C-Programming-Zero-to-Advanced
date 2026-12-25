/* Day 027 · Nested Loops
 * Rectangle and right triangle of stars
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

int main(void)
{
    int rows = 4, cols = 6;
    for (int i = 1; i <= rows; i++) {
        for (int j = 1; j <= cols; j++)
            printf("* ");
        printf("\n");
    }
    printf("\n");

    int n = 5;
    for (int i = 1; i <= n; i++) {          /* row i has i stars */
        for (int j = 1; j <= i; j++)
            printf("* ");
        printf("\n");
    }
    return 0;
}
