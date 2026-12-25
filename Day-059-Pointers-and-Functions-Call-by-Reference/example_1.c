/* Day 059 · Pointers and Functions: Call by Reference
 * Changing caller variables: swap, increment, normalize
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

void swap(int *a, int *b)            { int t = *a; *a = *b; *b = t; }
void increment(int *counter)         { (*counter)++; }
void clamp(double *v, double lo, double hi)
{
    if (*v < lo) *v = lo;
    if (*v > hi) *v = hi;
}

int main(void)
{
    int x = 3, y = 8;
    swap(&x, &y);
    printf("x = %d, y = %d\n", x, y);

    int visits = 0;
    for (int i = 0; i < 5; i++) increment(&visits);
    printf("visits = %d\n", visits);

    double duty = 1.25;              /* a PWM duty cycle must stay between 0 and 1 */
    clamp(&duty, 0.0, 1.0);
    printf("duty = %.2f\n", duty);
    return 0;
}
