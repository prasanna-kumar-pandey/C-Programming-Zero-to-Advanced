/* Day 019 · The Math Library: math.h
 * Compound interest and distance between points
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <math.h>

int main(void)
{
    double principal = 50000, rate = 7.5, years = 5;
    double amount = principal * pow(1 + rate / 100, years);
    printf("Rs %.0f at %.1f%% for %.0f years -> Rs %.2f (interest Rs %.2f)\n",
           principal, rate, years, amount, amount - principal);

    double x1 = 1, y1 = 2, x2 = 7, y2 = 10;
    printf("Distance between (%.0f,%.0f) and (%.0f,%.0f) = %.2f\n", x1, y1, x2, y2, hypot(x2 - x1, y2 - y1));

    /* How many years to double money at 7.5%? n = log(2) / log(1 + r) */
    printf("Money doubles in %.2f years\n", log(2) / log(1 + rate / 100));
    return 0;
}
