/* Day 020 · Practice Day: Simple Programs with Input, Output and Operators
 * Simple interest, temperature and area of a triangle
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
// Input: 25000 8.5 3
// Input: 37.5
// Input: 5 6 7
#include <stdio.h>
#include <math.h>

int main(void)
{
    double p, r, t;
    printf("Principal, rate, time: ");
    scanf("%lf %lf %lf", &p, &r, &t);
    printf("\nSimple interest = %.2f\n", p * r * t / 100);

    double c;
    printf("Temperature in Celsius: ");
    scanf("%lf", &c);
    printf("\n%.1f C = %.1f F = %.2f K\n", c, c * 9 / 5 + 32, c + 273.15);

    double a, b, s;
    printf("Sides of a triangle: ");
    scanf("%lf %lf %lf", &a, &b, &s);
    double half = (a + b + s) / 2;                      /* Heron's formula */
    printf("\nArea = %.3f\n", sqrt(half * (half - a) * (half - b) * (half - s)));
    return 0;
}
