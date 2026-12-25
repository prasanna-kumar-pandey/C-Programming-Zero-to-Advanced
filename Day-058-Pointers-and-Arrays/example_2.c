/* Day 058 · Pointers and Arrays
 * An array is not a pointer: sizeof and &
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

int main(void)
{
    int a[5] = {1, 2, 3, 4, 5};
    int *p = a;

    printf("sizeof a = %zu, sizeof p = %zu\n", sizeof a, sizeof p);
    printf("a       = %p\n", (void *)a);
    printf("&a      = %p (same address, different type)\n", (void *)&a);
    printf("a + 1   = %p (next int: +4 bytes)\n", (void *)(a + 1));
    printf("&a + 1  = %p (next whole array: +20 bytes)\n", (void *)(&a + 1));

    p++;            /* fine: p is a variable */
    /* a++;            error: an array name cannot be changed */
    printf("after p++, *p = %d\n", *p);
    return 0;
}
