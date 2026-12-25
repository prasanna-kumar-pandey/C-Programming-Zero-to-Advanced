/* Day 017 · Operator Precedence and Associativity
 * A formula: quadratic roots with correct precedence
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <math.h>

int main(void)
{
    double a = 2, b = -7, c = 3;
    double d = b * b - 4 * a * c;            /* discriminant */

    /* Wrong: -b + sqrt(d) / 2 * a divides only sqrt(d) and then multiplies by a */
    double wrong = -b + sqrt(d) / 2 * a;
    double root1 = (-b + sqrt(d)) / (2 * a);
    double root2 = (-b - sqrt(d)) / (2 * a);

    printf("Discriminant = %.2f\n", d);
    printf("Wrong root   = %.2f\n", wrong);
    printf("Roots        = %.2f and %.2f\n", root1, root2);
    return 0;
}
