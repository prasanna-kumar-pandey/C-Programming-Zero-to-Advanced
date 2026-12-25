/* Day 035 · Storage Classes: auto, register, static and extern
 * auto, register and static locals
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

double running_average(double x)
{
    static double sum = 0;          /* keeps values between calls */
    static int count = 0;
    sum += x;
    count++;
    return sum / count;
}

int main(void)
{
    auto int a = 5;                 /* 'auto' is the default; the keyword is never needed */
    register int i;                 /* only a hint; &i is not allowed */
    int total = 0;
    for (i = 1; i <= 100; i++)
        total += i;
    printf("a = %d, total = %d\n", a, total);

    double samples[] = {230.5, 229.0, 231.5, 228.0};
    for (int k = 0; k < 4; k++)
        printf("after sample %.1f, running average = %.2f\n", samples[k], running_average(samples[k]));
    return 0;
}
