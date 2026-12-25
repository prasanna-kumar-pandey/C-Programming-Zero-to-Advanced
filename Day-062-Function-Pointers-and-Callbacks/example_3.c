/* Day 062 · Function Pointers and Callbacks
 * Numerical methods with a function as a parameter
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <math.h>

/* Trapezoidal rule: integral of f from a to b with n strips */
double integrate(double (*f)(double), double a, double b, int n)
{
    double h = (b - a) / n, s = (f(a) + f(b)) / 2;
    for (int i = 1; i < n; i++)
        s += f(a + i * h);
    return s * h;
}

/* Newton-Raphson needs the function and its derivative */
double newton(double (*f)(double), double (*df)(double), double x)
{
    for (int i = 0; i < 20; i++)
        x -= f(x) / df(x);
    return x;
}

double square(double x)    { return x * x; }
double f(double x)         { return x * x * x - 2 * x - 5; }
double df(double x)        { return 3 * x * x - 2; }
double v_squared(double t) { double v = 325.27 * sin(100 * acos(-1.0) * t); return v * v; }

int main(void)
{
    printf("integral of x^2 from 0 to 3 = %.6f (exact 9)\n", integrate(square, 0, 3, 1000));
    printf("integral of sin from 0 to pi = %.6f (exact 2)\n", integrate(sin, 0, acos(-1.0), 1000));
    printf("root of x^3 - 2x - 5 = %.10f\n", newton(f, df, 2));

    double T = 0.02;                    /* one cycle of 50 Hz */
    double rms = sqrt(integrate(v_squared, 0, T, 2000) / T);
    printf("RMS of a 325.27 V peak sine wave = %.2f V\n", rms);
    return 0;
}
