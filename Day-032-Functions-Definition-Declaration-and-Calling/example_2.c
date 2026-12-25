/* Day 032 · Functions: Definition, Declaration and Calling
 * Functions that return early and return bool
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>
#include <stdbool.h>

bool is_prime(int n)
{
    if (n < 2)
        return false;              /* early return */
    for (int d = 2; d * d <= n; d++)
        if (n % d == 0)
            return false;
    return true;
}

char grade(double percent)
{
    if (percent >= 90) return 'O';
    if (percent >= 75) return 'A';
    if (percent >= 60) return 'B';
    if (percent >= 40) return 'C';
    return 'F';
}

int main(void)
{
    for (int n = 1; n <= 20; n++)
        if (is_prime(n))
            printf("%d ", n);
    printf("are the primes up to 20\n");

    double p[] = {95.5, 81, 64, 39.9};
    for (int i = 0; i < 4; i++)
        printf("%.1f%% -> grade %c\n", p[i], grade(p[i]));
    return 0;
}
