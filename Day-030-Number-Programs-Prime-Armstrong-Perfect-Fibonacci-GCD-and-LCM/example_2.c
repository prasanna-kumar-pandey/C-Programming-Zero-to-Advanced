/* Day 030 · Number Programs: Prime, Armstrong, Perfect, Fibonacci, GCD and LCM
 * GCD, LCM, Fibonacci and prime factors
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
// Input: 84 120
#include <stdio.h>

int main(void)
{
    int a, b;
    printf("Two numbers: ");
    scanf("%d %d", &a, &b);

    int x = a, y = b;
    while (y != 0) {               /* Euclid's algorithm */
        int r = x % y;
        x = y;
        y = r;
    }
    printf("\nGCD(%d, %d) = %d\n", a, b, x);
    printf("LCM(%d, %d) = %d\n", a, b, a / x * b);

    printf("Fibonacci: ");
    long long f1 = 0, f2 = 1;
    for (int i = 0; i < 15; i++) {
        printf("%lld ", f1);
        long long next = f1 + f2;
        f1 = f2;
        f2 = next;
    }

    int n = a * b;
    printf("\nPrime factors of %d: ", n);
    for (int d = 2; d * d <= n; d++)
        while (n % d == 0) {
            printf("%d ", d);
            n /= d;
        }
    if (n > 1) printf("%d", n);
    printf("\n");
    return 0;
}
