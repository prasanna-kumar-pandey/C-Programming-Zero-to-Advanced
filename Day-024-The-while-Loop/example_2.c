/* Day 024 · The while Loop
 * Digit problems: count, sum, reverse and palindrome
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
// Input: 12321
#include <stdio.h>

int main(void)
{
    long n;
    printf("Enter a number: ");
    scanf("%ld", &n);

    long original = n, reversed = 0;
    int digits = 0, sum = 0;
    if (n < 0) n = -n;
    while (n > 0) {
        int d = n % 10;          /* last digit */
        sum += d;
        reversed = reversed * 10 + d;
        digits++;
        n /= 10;                 /* remove last digit */
    }
    printf("\nDigits: %d, sum of digits: %d, reversed: %ld\n", digits, sum, reversed);
    printf("%ld %s a palindrome\n", original, reversed == (original < 0 ? -original : original) ? "is" : "is not");
    return 0;
}
