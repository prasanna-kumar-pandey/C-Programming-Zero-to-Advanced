/* Day 005 · Building Blocks: Character Set, Tokens, Keywords, Identifiers and Comments
 * sizeof is a keyword (operator), not a function
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

int main(void)
{
    /* sizeof gives the size in bytes; %zu prints a size_t value */
    printf("sizeof(char)   = %zu\n", sizeof(char));
    printf("sizeof(int)    = %zu\n", sizeof(int));
    printf("sizeof(double) = %zu\n", sizeof(double));
    int x = 5;
    printf("sizeof x       = %zu (no parentheses needed for a variable)\n", sizeof x);
    return 0;
}
