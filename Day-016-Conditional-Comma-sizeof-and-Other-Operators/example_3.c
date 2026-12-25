/* Day 016 · Conditional, Comma, sizeof and Other Operators
 * Address-of and indirection: a first look at pointers
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

int main(void)
{
    int marks = 91;
    int *p = &marks;          /* p holds the address of marks */

    printf("Value of marks      : %d\n", marks);
    printf("Address of marks    : %p\n", (void *)&marks);
    printf("Value stored in p   : %p\n", (void *)p);
    printf("Value at address p  : %d\n", *p);

    *p = 95;                  /* change marks through the pointer */
    printf("marks after *p = 95 : %d\n", marks);
    return 0;
}
