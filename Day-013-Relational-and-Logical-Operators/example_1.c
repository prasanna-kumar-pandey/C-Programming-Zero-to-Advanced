/* Day 013 · Relational and Logical Operators
 * Comparison results are 1 or 0
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

// WARNING EXPECTED: gcc -Wall warns about "10 < x < 20" below. That is the point of the example.
int main(void)
{
    int a = 10, b = 20;
    printf("a <  b : %d\n", a < b);
    printf("a >  b : %d\n", a > b);
    printf("a <= 10: %d\n", a <= 10);
    printf("a == b : %d\n", a == b);
    printf("a != b : %d\n", a != b);

    int x = 25;
    printf("\nWrong: 10 < x < 20 gives %d\n", 10 < x < 20);    /* (10 < 25) = 1, then 1 < 20 = 1 */
    printf("Right: x > 10 && x < 20 gives %d\n", x > 10 && x < 20);
    return 0;
}
