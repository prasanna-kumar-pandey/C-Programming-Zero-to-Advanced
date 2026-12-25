/* Day 030 · Number Programs: Prime, Armstrong, Perfect, Fibonacci, GCD and LCM
 * Prime, perfect, Armstrong and strong numbers
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

int main(void)
{
    printf("Primes up to 50: ");
    for (int n = 2; n <= 50; n++) {
        int prime = 1;
        for (int d = 2; d * d <= n; d++)
            if (n % d == 0) { prime = 0; break; }
        if (prime) printf("%d ", n);
    }

    printf("\nPerfect numbers up to 10000: ");
    for (int n = 2; n <= 10000; n++) {
        int sum = 1;
        for (int d = 2; d * d <= n; d++)
            if (n % d == 0) {
                sum += d;
                if (d != n / d) sum += n / d;
            }
        if (sum == n) printf("%d ", n);
    }

    printf("\nArmstrong numbers up to 10000: ");
    for (int n = 1; n <= 10000; n++) {
        int digits = 0;
        for (int t = n; t > 0; t /= 10) digits++;
        int sum = 0;
        for (int t = n; t > 0; t /= 10) {
            int p = 1;
            for (int k = 0; k < digits; k++) p *= t % 10;
            sum += p;
        }
        if (sum == n) printf("%d ", n);
    }

    printf("\nStrong numbers up to 100000: ");
    int fact[10] = {1, 1, 2, 6, 24, 120, 720, 5040, 40320, 362880};
    for (int n = 1; n <= 100000; n++) {
        int sum = 0;
        for (int t = n; t > 0; t /= 10) sum += fact[t % 10];
        if (sum == n) printf("%d ", n);
    }
    printf("\n");
    return 0;
}
