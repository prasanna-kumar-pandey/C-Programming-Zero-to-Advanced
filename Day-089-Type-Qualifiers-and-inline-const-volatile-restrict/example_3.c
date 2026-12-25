/* Day 089 · Type Qualifiers and inline: const, volatile, restrict
 * restrict and inline
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

static inline double clampd(double x, double lo, double hi)
{
    return x < lo ? lo : x > hi ? hi : x;
}

/* restrict: out, a and b never overlap, so the compiler may vectorize the loop */
void add_vectors(double *restrict out, const double *restrict a, const double *restrict b, int n)
{
    for (int i = 0; i < n; i++)
        out[i] = a[i] + b[i];
}

int main(void)
{
    double a[5] = {1, 2, 3, 4, 5}, b[5] = {10, 20, 30, 40, 50}, c[5];
    add_vectors(c, a, b, 5);
    for (int i = 0; i < 5; i++) printf("%.0f ", c[i]);
    printf("\n");

    double duty[] = {-0.2, 0.45, 1.3};
    for (int i = 0; i < 3; i++) printf("clamp(%.2f) = %.2f\n", duty[i], clampd(duty[i], 0, 1));
    return 0;
}
