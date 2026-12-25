/* Day 027 · Nested Loops
 * Multiplication table grid
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

int main(void)
{
    printf("    |");
    for (int j = 1; j <= 10; j++)
        printf("%4d", j);
    printf("\n----+----------------------------------------\n");

    for (int i = 1; i <= 10; i++) {
        printf("%3d |", i);
        for (int j = 1; j <= 10; j++)
            printf("%4d", i * j);
        printf("\n");
    }
    return 0;
}
