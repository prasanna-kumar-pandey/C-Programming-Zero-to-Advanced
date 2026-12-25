/* Day 033 · Parameters, Arguments and Call by Value
 * Call by value: the original does not change
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

void try_to_double(int x)
{
    x = x * 2;
    printf("  inside the function: x = %d\n", x);
}

void really_double(int *p)          /* receives the ADDRESS */
{
    *p = *p * 2;
}

int main(void)
{
    int n = 21;
    printf("before: n = %d\n", n);
    try_to_double(n);
    printf("after try_to_double: n = %d (unchanged, the function got a copy)\n", n);

    really_double(&n);
    printf("after really_double(&n): n = %d\n", n);
    return 0;
}
