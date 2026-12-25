/* Day 002 · Setup: Installing a C Compiler and an Editor
 * A program that needs the math library (-lm)
 */
// Compile: gcc example_2.c -o example_2 -lm
// Run: ./example_2
#include <stdio.h>
#include <math.h>

int main(void)
{
    double x = 2.0;
    printf("sqrt(%.1f) = %.6f\n", x, sqrt(x));
    printf("2 to the power 10 = %.0f\n", pow(2, 10));
    double pi = acos(-1.0);          /* M_PI is not part of standard C */
    printf("sin(90 degrees) = %.2f\n", sin(90 * pi / 180));
    return 0;
}
