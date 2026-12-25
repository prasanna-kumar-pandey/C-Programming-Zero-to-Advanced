/* Day 001 · What is C and Why Learn It
 * A peek at what is coming: variables, a loop and a function
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

/* A function that returns the square of a number */
int square(int x)
{
    return x * x;
}

int main(void)
{
    printf("Number  Square\n");
    for (int n = 1; n <= 5; n++)
        printf("%6d  %6d\n", n, square(n));
    return 0;
}
