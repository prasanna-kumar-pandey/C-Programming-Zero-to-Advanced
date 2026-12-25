/* Day 009 · Constants and Literals
 * Macro pitfall: why parentheses matter
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

#define SQUARE_BAD(x)  x * x
#define SQUARE(x)      ((x) * (x))

int main(void)
{
    int a = 3;
    printf("SQUARE_BAD(a + 1) = %d   (expands to a + 1 * a + 1 = 7)\n", SQUARE_BAD(a + 1));
    printf("SQUARE(a + 1)     = %d  (expands to ((a + 1) * (a + 1)) = 16)\n", SQUARE(a + 1));
    printf("100 / SQUARE(5)   = %d\n", 100 / SQUARE(5));
    return 0;
}
