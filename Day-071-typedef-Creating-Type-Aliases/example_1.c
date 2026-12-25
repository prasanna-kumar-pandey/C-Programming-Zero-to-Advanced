/* Day 071 · typedef: Creating Type Aliases
 * typedef for structs, numbers and arrays
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>
#include <math.h>

typedef double Real;                    /* switch precision in one place */
typedef struct { Real re, im; } Complex;
typedef struct { Real r, theta_deg; } Polar;
typedef Real Vector3[3];

Polar to_polar(Complex z)
{
    Polar p = {hypot(z.re, z.im), atan2(z.im, z.re) * 180 / acos(-1.0)};
    return p;
}

Real dot(const Vector3 a, const Vector3 b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

int main(void)
{
    Complex z = {3, 4};
    Polar p = to_polar(z);
    printf("%.1f + %.1fj = %.1f at %.2f degrees\n", z.re, z.im, p.r, p.theta_deg);

    Vector3 force = {2, 0, 1}, displacement = {5, 3, 4};
    printf("work = F . d = %.1f J\n", dot(force, displacement));
    return 0;
}
