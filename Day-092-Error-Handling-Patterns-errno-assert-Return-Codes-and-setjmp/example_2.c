/* Day 092 · Error Handling Patterns: errno, assert, Return Codes and setjmp
 * assert for programmer errors, errno for library errors
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>
#include <assert.h>
#include <errno.h>
#include <math.h>
#include <string.h>

double safe_average(const double *a, int n)
{
    assert(a != NULL);            /* a bug in the CALLER if this fails */
    assert(n > 0);
    double s = 0;
    for (int i = 0; i < n; i++) s += a[i];
    return s / n;
}

int main(void)
{
    double data[] = {2, 4, 9};
    printf("average = %.2f\n", safe_average(data, 3));
    /* safe_average(NULL, 3);  would stop with: Assertion `a != NULL' failed. */

    errno = 0;
    double r = log(-1.0);         /* domain error */
    if (errno == EDOM) printf("log(-1): %s (result %f)\n", strerror(errno), r);

    errno = 0;
    double big = exp(1000.0);     /* overflow */
    if (errno == ERANGE) printf("exp(1000): %s (result %f)\n", strerror(errno), big);
    return 0;
}
