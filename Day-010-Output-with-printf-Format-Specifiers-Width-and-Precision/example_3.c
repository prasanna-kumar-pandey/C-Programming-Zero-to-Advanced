/* Day 010 · Output with printf: Format Specifiers, Width and Precision
 * puts and putchar
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

int main(void)
{
    puts("puts prints a string and a new line automatically.");
    puts("Second line.");

    for (char c = 'a'; c <= 'z'; c++)
        putchar(c);
    putchar('\n');

    /* Print a number digit by digit with putchar */
    int number = 2025;
    putchar('0' + number / 1000);
    putchar('0' + number / 100 % 10);
    putchar('0' + number / 10 % 10);
    putchar('0' + number % 10);
    putchar('\n');
    return 0;
}
