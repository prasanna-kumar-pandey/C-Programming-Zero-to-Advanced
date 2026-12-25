/* Day 036 · Recursion: Functions that Call Themselves
 * Sum of digits, power, GCD and reverse printing
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

int sum_digits(int n)          { return n == 0 ? 0 : n % 10 + sum_digits(n / 10); }
int gcd(int a, int b)          { return b == 0 ? a : gcd(b, a % b); }       /* tail recursive */

double power(double x, int n)  /* fast power: x^n = (x^(n/2))^2 */
{
    if (n == 0) return 1;
    if (n < 0)  return 1 / power(x, -n);
    double half = power(x, n / 2);
    return n % 2 == 0 ? half * half : half * half * x;
}

void print_binary(int n)
{
    if (n > 1)
        print_binary(n / 2);   /* print the higher bits first */
    printf("%d", n % 2);
}

void count_down(int n)
{
    if (n == 0) { printf("Lift off!\n"); return; }
    printf("%d ", n);
    count_down(n - 1);
}

int main(void)
{
    printf("sum_digits(98765) = %d\n", sum_digits(98765));
    printf("gcd(1071, 462)    = %d\n", gcd(1071, 462));
    printf("power(2, 30)      = %.0f\n", power(2, 30));
    printf("power(2, -3)      = %f\n", power(2, -3));
    printf("binary of 37      = ");
    print_binary(37);
    printf("\n");
    count_down(5);
    return 0;
}
