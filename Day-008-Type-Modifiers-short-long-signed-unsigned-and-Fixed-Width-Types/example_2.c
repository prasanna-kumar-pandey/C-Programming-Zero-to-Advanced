/* Day 008 · Type Modifiers: short, long, signed, unsigned and Fixed-Width Types
 * Unsigned wrap-around and avoiding signed overflow
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>
#include <limits.h>

int main(void)
{
    unsigned int u = UINT_MAX;
    printf("UINT_MAX     = %u\n", u);
    printf("UINT_MAX + 1 = %u  (wraps to 0)\n", u + 1u);

    unsigned char counter = 250;
    for (int i = 0; i < 10; i++)
        counter++;                     /* 250 + 10 = 260 -> 260 - 256 = 4 */
    printf("unsigned char 250 + 10 = %d\n", counter);

    int a = INT_MAX, b = 1;
    /* a + b would be signed overflow (undefined behaviour). Check first: */
    if (a > INT_MAX - b)
        printf("a + b would overflow an int; using long long: %lld\n", (long long)a + b);

    /* Factorial of 20 needs 64 bits */
    unsigned long long fact = 1;
    for (int i = 1; i <= 20; i++)
        fact *= i;
    printf("20! = %llu\n", fact);
    return 0;
}
