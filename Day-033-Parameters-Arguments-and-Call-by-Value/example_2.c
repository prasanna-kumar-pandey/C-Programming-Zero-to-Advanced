/* Day 033 · Parameters, Arguments and Call by Value
 * Swap: why it needs pointers
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

void swap_wrong(int a, int b)
{
    int t = a; a = b; b = t;          /* swaps the copies only */
}

void swap(int *a, int *b)
{
    int t = *a; *a = *b; *b = t;      /* swaps the caller's variables */
}

int main(void)
{
    int x = 1, y = 2;
    swap_wrong(x, y);
    printf("after swap_wrong: x = %d, y = %d\n", x, y);
    swap(&x, &y);
    printf("after swap      : x = %d, y = %d\n", x, y);
    return 0;
}
