/* Day 018 · Type Conversion and Type Casting
 * Explicit casting: average, percentage and rounding
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

int main(void)
{
    int total = 437, count = 5;

    double wrong1 = total / count;              /* 87.000000: division done in int */
    double wrong2 = (double)(total / count);    /* still 87.0 */
    double right  = (double)total / count;      /* 87.4 */
    printf("wrong1 = %f, wrong2 = %f, right = %f\n", wrong1, wrong2, right);

    int obtained = 341, maximum = 500;
    printf("Percentage = %.2f%%\n", obtained * 100.0 / maximum);

    double values[] = {2.4, 2.5, 2.6, 7.49};
    for (int k = 0; k < 4; k++)
        printf("%.2f -> truncated %d, rounded %d\n", values[k], (int)values[k], (int)(values[k] + 0.5));
    return 0;
}
