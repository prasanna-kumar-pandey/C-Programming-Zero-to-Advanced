/* Day 034 · Scope and Lifetime of Variables
 * Local, global and block scope
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

int counter = 0;                /* global: visible in every function below */

void increment(void)
{
    counter++;                  /* uses the global */
    int local = 10;             /* exists only during this call */
    local++;
    printf("  increment(): counter = %d, local = %d\n", counter, local);
}

int main(void)
{
    increment();
    increment();

    int x = 1;
    {                           /* an inner block */
        int y = 2;
        printf("inside the block: x = %d, y = %d\n", x, y);
    }
    /* printf("%d", y);  error: y is not visible here */

    for (int i = 0; i < 2; i++) { /* i exists only in the loop */ }
    printf("global counter in main = %d\n", counter);
    return 0;
}
