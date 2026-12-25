/* Day 026 · The for Loop
 * A table of values: charging of a capacitor
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <math.h>

int main(void)
{
    double V = 12.0, R = 10e3, C = 100e-6;     /* 12 V, 10 kOhm, 100 uF */
    double tau = R * C;                         /* time constant = 1 s */

    printf("Time constant tau = %.2f s\n\n", tau);
    printf("%8s %10s %8s\n", "t (s)", "Vc (V)", "% full");
    for (int k = 0; k <= 10; k++) {            /* count with an int, compute the double */
        double t = k * 0.5;
        double vc = V * (1 - exp(-t / tau));
        printf("%8.1f %10.3f %7.1f%%\n", t, vc, 100 * vc / V);
    }
    return 0;
}
