/* Day 007 · Data Types: int, char, float and double
 * Characters and their ASCII codes
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

int main(void)
{
    char c = 'A';
    printf("'%c' has ASCII code %d\n", c, c);
    printf("Next letter: %c\n", c + 1);
    printf("Lower case of %c is %c\n", c, c + 32);

    char digit = '7';
    int value = digit - '0';        /* convert a digit character to its number */
    printf("Character '%c' as a number: %d\n", digit, value);

    printf("\nPrintable ASCII table (part):\n");
    for (int code = 65; code <= 74; code++)
        printf("%d=%c  ", code, code);
    printf("\n");
    return 0;
}
