/* Day 021 · Decision Making: if and if-else
 * Common if mistakes (and the correct versions)
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

int main(void)
{
    int x = -5;

    /* Mistake 1: a semicolon after the condition makes an empty if.
       if (x > 0);
           printf("positive\n");      <- would ALWAYS print            */
    if (x > 0) {
        printf("positive\n");
    }

    /* Mistake 2: without braces only the first line is inside the if */
    if (x > 0)
        printf("positive\n");
    printf("This line always runs (it is not part of the if)\n");

    /* Mistake 3: dangling else. The else belongs to the inner if. */
    int a = 1, b = 0;
    if (a) {
        if (b)
            printf("a and b\n");
        else
            printf("a but not b\n");
    }
    return 0;
}
