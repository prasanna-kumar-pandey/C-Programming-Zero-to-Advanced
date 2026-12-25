/* Day 007 · Data Types: int, char, float and double
 * float vs double precision and comparing decimals
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <math.h>

int main(void)
{
    float  f = 1.0f / 3.0f;
    double d = 1.0 / 3.0;
    printf("float  1/3 = %.20f\n", f);
    printf("double 1/3 = %.20f\n", d);

    double a = 0.1 + 0.2;
    printf("\n0.1 + 0.2 = %.17f\n", a);
    printf("0.1 + 0.2 == 0.3 ?  %s\n", a == 0.3 ? "yes" : "no");
    printf("fabs(a - 0.3) < 1e-9 ?  %s\n", fabs(a - 0.3) < 1e-9 ? "yes" : "no");

    float big = 16777216.0f;        /* 2^24 */
    printf("\nfloat 16777216 + 1 = %.1f (float cannot store it!)\n", big + 1.0f);
    return 0;
}
