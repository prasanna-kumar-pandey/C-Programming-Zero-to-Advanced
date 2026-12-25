/* Day 019 · The Math Library: math.h
 * AC circuit: impedance, phase angle and power factor
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>
#include <math.h>

int main(void)
{
    const double PI = acos(-1.0);
    double R = 30.0;          /* ohm */
    double L = 0.1;           /* henry */
    double f = 50.0;          /* Hz */
    double V = 230.0;         /* rms volts */

    double XL = 2 * PI * f * L;               /* inductive reactance */
    double Z = hypot(R, XL);                  /* sqrt(R^2 + XL^2) */
    double I = V / Z;
    double phi = atan2(XL, R);                /* radians */
    double pf = cos(phi);

    printf("XL = %.2f ohm\n", XL);
    printf("Z  = %.2f ohm\n", Z);
    printf("I  = %.3f A\n", I);
    printf("Phase angle  = %.2f degrees (current lags)\n", phi * 180 / PI);
    printf("Power factor = %.3f\n", pf);
    printf("Real power   = %.1f W\n", V * I * pf);
    printf("Reactive     = %.1f VAR\n", V * I * sin(phi));
    return 0;
}
