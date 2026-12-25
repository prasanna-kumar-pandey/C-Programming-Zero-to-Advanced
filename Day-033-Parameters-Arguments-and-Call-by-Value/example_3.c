/* Day 033 · Parameters, Arguments and Call by Value
 * Returning several results through output parameters
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

/* Returns 1 on success; quotient and remainder are written through pointers */
int divide(int dividend, int divisor, int *quotient, int *remainder)
{
    if (divisor == 0)
        return 0;
    *quotient = dividend / divisor;
    *remainder = dividend % divisor;
    return 1;
}

void min_max_avg(int a, int b, int c, int *min, int *max, double *avg)
{
    *min = a; *max = a;
    if (b < *min) *min = b;
    if (c < *min) *min = c;
    if (b > *max) *max = b;
    if (c > *max) *max = c;
    *avg = (a + b + c) / 3.0;
}

int main(void)
{
    int q, r;
    if (divide(47, 5, &q, &r))
        printf("47 / 5 = %d remainder %d\n", q, r);
    if (!divide(10, 0, &q, &r))
        printf("10 / 0: cannot divide\n");

    int lo, hi;
    double avg;
    min_max_avg(72, 95, 64, &lo, &hi, &avg);
    printf("min = %d, max = %d, average = %.2f\n", lo, hi, avg);
    return 0;
}
