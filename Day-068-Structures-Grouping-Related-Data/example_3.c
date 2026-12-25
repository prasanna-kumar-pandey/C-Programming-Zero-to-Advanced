/* Day 068 · Structures: Grouping Related Data
 * Structures for points, rectangles and complex numbers
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <math.h>

struct Point { double x, y; };
struct Complex { double re, im; };

double distance(struct Point a, struct Point b)
{
    return hypot(b.x - a.x, b.y - a.y);
}

struct Complex c_mul(struct Complex a, struct Complex b)    /* returning a struct */
{
    struct Complex r = {a.re * b.re - a.im * b.im, a.re * b.im + a.im * b.re};
    return r;
}

int main(void)
{
    struct Point p = {1, 2}, q = {4, 6};
    printf("distance = %.2f\n", distance(p, q));

    struct Complex v = {230, 0};            /* voltage phasor */
    struct Complex y = {0.02, -0.015};      /* admittance in siemens */
    struct Complex i = c_mul(v, y);         /* I = V * Y */
    printf("I = %.2f %+.2fj A, |I| = %.2f A, angle = %.1f deg\n",
           i.re, i.im, hypot(i.re, i.im), atan2(i.im, i.re) * 180 / acos(-1.0));
    return 0;
}
