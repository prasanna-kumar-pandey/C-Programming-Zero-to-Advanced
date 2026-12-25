/* Day 059 · Pointers and Functions: Call by Reference
 * Statistics of an array returned through pointers
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <math.h>

void stats(const double *x, int n, double *mean, double *sd, double *min, double *max)
{
    double s = 0, s2 = 0;
    *min = *max = x[0];
    for (int i = 0; i < n; i++) {
        s += x[i];
        s2 += x[i] * x[i];
        if (x[i] < *min) *min = x[i];
        if (x[i] > *max) *max = x[i];
    }
    *mean = s / n;
    *sd = sqrt(s2 / n - (*mean) * (*mean));
}

int main(void)
{
    double volts[] = {229.5, 231.0, 230.2, 228.7, 232.1, 230.0};
    double mean, sd, lo, hi;
    stats(volts, 6, &mean, &sd, &lo, &hi);
    printf("mean %.2f V, standard deviation %.3f V, range %.1f to %.1f V\n", mean, sd, lo, hi);
    return 0;
}
