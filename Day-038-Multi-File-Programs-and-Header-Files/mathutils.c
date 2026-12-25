/* Day 038 · Multi-File Programs and Header Files — The implementation */
#include "mathutils.h"         /* the .c file includes its own header: the compiler checks they match */

int mu_calls = 0;              /* definition of the shared counter */

static void count_call(void)   /* private helper: not in the header */
{
    mu_calls++;
}

unsigned long long mu_factorial(int n)
{
    count_call();
    unsigned long long f = 1;
    for (int i = 2; i <= n; i++)
        f *= i;
    return f;
}

int mu_is_prime(int n)
{
    count_call();
    if (n < 2) return 0;
    for (int d = 2; d * d <= n; d++)
        if (n % d == 0) return 0;
    return 1;
}

int mu_gcd(int a, int b)
{
    count_call();
    while (b != 0) {
        int r = a % b;
        a = b;
        b = r;
    }
    return a;
}

double mu_mean(const double values[], int count)
{
    count_call();
    double sum = 0;
    for (int i = 0; i < count; i++)
        sum += values[i];
    return count > 0 ? sum / count : 0;
}
