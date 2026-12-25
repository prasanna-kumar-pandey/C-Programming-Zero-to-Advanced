/* Day 090 · Modern C: C99, C11 and C23 Features
 * complex numbers with complex.h
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <complex.h>
#include <math.h>

int main(void)
{
    const double PI = acos(-1.0);
    double f = 50, R = 10, L = 0.05, C = 200e-6;
    double w = 2 * PI * f;

    double complex ZR = R;
    double complex ZL = I * w * L;              /* I is the imaginary unit from complex.h */
    double complex ZC = 1.0 / (I * w * C);
    double complex Z = ZR + ZL + ZC;            /* series RLC */
    double complex V = 230;
    double complex current = V / Z;

    printf("ZL = %.3fj, ZC = %.3fj ohm\n", cimag(ZL), cimag(ZC));
    printf("Z  = %.3f %+.3fj ohm, |Z| = %.3f ohm\n", creal(Z), cimag(Z), cabs(Z));
    printf("I  = %.3f A at %.2f degrees\n", cabs(current), carg(current) * 180 / PI);
    printf("resonant frequency = %.2f Hz\n", 1 / (2 * PI * sqrt(L * C)));
    return 0;
}
