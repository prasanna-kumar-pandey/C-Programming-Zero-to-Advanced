/* Day 016 · Conditional, Comma, sizeof and Other Operators
 * The comma operator and sizeof
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

int main(void)
{
    int x = (printf("first "), printf("second "), 42);   /* value of the last expression */
    printf("\nx = %d\n", x);

    for (int i = 0, j = 10; i < j; i += 3, j -= 3)
        printf("i = %d, j = %d\n", i, j);

    int n = 5;
    size_t s = sizeof(n++);              /* not evaluated: n stays 5 (clang even warns about it) */
    printf("sizeof(n++) = %zu, n = %d\n", s, n);

    double readings[24];
    printf("Array of %zu bytes holds %zu doubles\n", sizeof readings, sizeof readings / sizeof readings[0]);
    return 0;
}
