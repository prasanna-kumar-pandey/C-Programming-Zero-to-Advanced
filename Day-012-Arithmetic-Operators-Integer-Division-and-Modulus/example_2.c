/* Day 012 · Arithmetic Operators, Integer Division and Modulus
 * Digits of a number with / and %
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
// Input: 4721
#include <stdio.h>

int main(void)
{
    int n;
    printf("Enter a 4-digit number: ");
    scanf("%d", &n);

    int thousands = n / 1000;
    int hundreds  = n / 100 % 10;
    int tens      = n / 10 % 10;
    int units     = n % 10;

    printf("\nDigits: %d %d %d %d\n", thousands, hundreds, tens, units);
    printf("Sum of digits: %d\n", thousands + hundreds + tens + units);
    printf("Reversed: %d%d%d%d\n", units, tens, hundreds, thousands);
    return 0;
}
