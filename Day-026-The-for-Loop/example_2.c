/* Day 026 · The for Loop
 * Factorial, power and sum of a series
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
// Input: 6
#include <stdio.h>

int main(void)
{
    int n;
    printf("Enter n: ");
    scanf("%d", &n);
    printf("\n");

    unsigned long long fact = 1;
    for (int i = 2; i <= n; i++)
        fact *= i;
    printf("%d! = %llu\n", n, fact);

    long long power = 1;
    for (int i = 0; i < n; i++)
        power *= 3;
    printf("3^%d = %lld\n", n, power);

    double series = 0;                    /* 1 + 1/2 + 1/3 + ... + 1/n */
    for (int i = 1; i <= n; i++)
        series += 1.0 / i;
    printf("Harmonic sum H(%d) = %.6f\n", n, series);

    double e = 1, term = 1;               /* e = 1 + 1/1! + 1/2! + ... */
    for (int i = 1; i <= 15; i++) {
        term /= i;
        e += term;
    }
    printf("e (15 terms) = %.10f\n", e);
    return 0;
}
