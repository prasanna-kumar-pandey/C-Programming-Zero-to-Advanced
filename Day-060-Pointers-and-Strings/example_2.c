/* Day 060 · Pointers and Strings
 * char array vs. pointer to a literal
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

int main(void)
{
    char arr[] = "volt";
    const char *ptr = "volt";

    arr[0] = 'V';                 /* OK: arr is our own copy */
    /* ptr[0] = 'V';              would not compile (const); without const: undefined behaviour */
    printf("arr = %s, ptr = %s\n", arr, ptr);

    ptr = "ampere";               /* OK: the pointer now points to another literal */
    /* arr = "ampere";            error: an array cannot be assigned */
    printf("ptr now = %s\n", ptr);

    printf("sizeof arr = %zu, sizeof ptr = %zu\n", sizeof arr, sizeof ptr);
    return 0;
}
