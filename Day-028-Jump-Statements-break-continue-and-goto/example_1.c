/* Day 028 · Jump Statements: break, continue and goto
 * break: stop at the first match
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
// Input: 91
#include <stdio.h>

int main(void)
{
    int n;
    printf("Enter a number: ");
    scanf("%d", &n);

    int is_prime = n > 1;
    int divisor = 0;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            is_prime = 0;
            divisor = i;
            break;                  /* found one divisor: stop checking */
        }
    }
    if (is_prime)
        printf("\n%d is prime\n", n);
    else if (divisor)
        printf("\n%d is not prime (divisible by %d)\n", n, divisor);
    else
        printf("\n%d is not prime\n", n);
    return 0;
}
