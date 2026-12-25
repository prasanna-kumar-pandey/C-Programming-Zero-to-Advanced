/* Day 019 · The Math Library: math.h
 * The main math functions
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>
#include <math.h>

int main(void)
{
    const double PI = acos(-1.0);
    double x = 2.0;

    printf("sqrt(2)      = %f\n", sqrt(x));
    printf("cbrt(27)     = %f\n", cbrt(27));
    printf("pow(2, 10)   = %f\n", pow(2, 10));
    printf("exp(1)       = %f\n", exp(1));
    printf("log(e)       = %f\n", log(exp(1)));
    printf("log10(1000)  = %f\n", log10(1000));
    printf("sin(30 deg)  = %f\n", sin(30 * PI / 180));
    printf("cos(60 deg)  = %f\n", cos(60 * PI / 180));
    printf("atan2(1, 1)  = %f deg\n", atan2(1, 1) * 180 / PI);
    printf("fabs(-4.5)   = %f\n", fabs(-4.5));
    printf("ceil(4.2) = %.0f, floor(4.8) = %.0f, round(4.5) = %.0f, trunc(-4.7) = %.0f\n",
           ceil(4.2), floor(4.8), round(4.5), trunc(-4.7));
    printf("fmod(10.5, 3) = %f\n", fmod(10.5, 3));
    printf("hypot(3, 4)  = %f\n", hypot(3, 4));
    printf("sqrt(-1) is NaN? %d\n", isnan(sqrt(-1.0)) ? 1 : 0);
    return 0;
}
