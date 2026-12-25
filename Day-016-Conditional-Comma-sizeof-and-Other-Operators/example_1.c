/* Day 016 · Conditional, Comma, sizeof and Other Operators
 * The ternary operator
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
// Input: 14 27 9
#include <stdio.h>

int main(void)
{
    int a, b, c;
    printf("Enter three numbers: ");
    scanf("%d %d %d", &a, &b, &c);

    int max2 = (a > b) ? a : b;
    int max3 = (a > b) ? (a > c ? a : c) : (b > c ? b : c);
    printf("\nLarger of first two: %d\n", max2);
    printf("Largest of three   : %d\n", max3);
    printf("%d is %s\n", a, a % 2 == 0 ? "even" : "odd");

    int units = 250;
    double rate = units <= 100 ? 3.5 : units <= 200 ? 4.5 : 6.0;
    printf("Rate for %d units: Rs %.2f/unit\n", units, rate);
    return 0;
}
