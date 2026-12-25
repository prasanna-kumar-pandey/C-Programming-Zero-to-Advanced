/* Day 014 · Assignment, Increment and Decrement Operators
 * Pre- vs. post-increment
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

int main(void)
{
    int x = 5;
    int a = x++;       /* a gets 5, then x becomes 6 */
    printf("a = x++  -> a = %d, x = %d\n", a, x);

    int b = ++x;       /* x becomes 7, then b gets 7 */
    printf("b = ++x  -> b = %d, x = %d\n", b, x);

    int c = x--;       /* c = 7, x = 6 */
    int d = --x;       /* x = 5, d = 5 */
    printf("c = x--  -> c = %d;  d = --x -> d = %d, x = %d\n", c, d, x);

    /* In a for loop on its own line, i++ and ++i do the same thing */
    for (int i = 0; i < 3; ++i)
        printf("i = %d\n", i);
    return 0;
}
