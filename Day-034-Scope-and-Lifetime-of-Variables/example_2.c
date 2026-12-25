/* Day 034 · Scope and Lifetime of Variables
 * Shadowing: an inner name hides an outer one
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

int value = 100;                    /* global */

int main(void)
{
    printf("global value = %d\n", value);
    int value = 5;                  /* local: hides the global inside main */
    printf("local value  = %d\n", value);
    {
        int value = 1;              /* hides main's value inside this block */
        printf("inner value  = %d\n", value);
    }
    printf("back in main = %d\n", value);
    return 0;
}
