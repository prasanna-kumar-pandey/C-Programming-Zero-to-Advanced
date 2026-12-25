/* Day 036 · Recursion: Functions that Call Themselves
 * Factorial and the call stack, traced
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

unsigned long long factorial(int n, int depth)
{
    for (int i = 0; i < depth; i++) printf("  ");
    printf("factorial(%d) called\n", n);
    if (n <= 1)
        return 1;                                   /* base case */
    unsigned long long result = n * factorial(n - 1, depth + 1);
    for (int i = 0; i < depth; i++) printf("  ");
    printf("factorial(%d) returns %llu\n", n, result);
    return result;
}

int main(void)
{
    printf("Result: %llu\n", factorial(5, 0));
    return 0;
}
