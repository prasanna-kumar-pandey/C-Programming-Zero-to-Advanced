/* Day 030 · Number Programs: Prime, Armstrong, Perfect, Fibonacci, GCD and LCM
 * Number system conversions
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
// Input: 156
#include <stdio.h>

int main(void)
{
    int n;
    printf("Decimal number: ");
    scanf("%d", &n);

    /* decimal -> binary (collect remainders, print in reverse) */
    int bits[32], count = 0;
    for (int t = n; t > 0; t /= 2)
        bits[count++] = t % 2;
    printf("\nBinary : ");
    for (int i = count - 1; i >= 0; i--) printf("%d", bits[i]);

    printf("\nOctal  : %o\nHex    : %X\n", n, n);

    /* binary (written as decimal digits) -> decimal */
    long binary = 10011100;
    int value = 0, base = 1;
    for (long t = binary; t > 0; t /= 10) {
        value += (t % 10) * base;
        base *= 2;
    }
    printf("Binary %ld = decimal %d\n", binary, value);
    return 0;
}
