/* Day 071 · typedef: Creating Type Aliases
 * The #define pitfall that typedef avoids
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

#define STRING_MACRO char *
typedef char *string_t;

int main(void)
{
    STRING_MACRO a, b;        /* expands to: char *a, b;   -> b is a plain char! */
    string_t c, d;            /* both c and d are char *   */

    a = "alpha";
    b = 'B';
    c = "gamma";
    d = "delta";
    printf("a = %s, b = %c (just a char), c = %s, d = %s\n", a, b, c, d);
    printf("sizeof b = %zu, sizeof d = %zu\n", sizeof b, sizeof d);
    return 0;
}
