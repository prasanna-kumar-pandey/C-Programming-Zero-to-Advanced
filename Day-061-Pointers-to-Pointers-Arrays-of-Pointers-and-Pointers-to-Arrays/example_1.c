/* Day 061 · Pointers to Pointers, Arrays of Pointers and Pointers to Arrays
 * Pointer to pointer
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

void point_to_bigger(int **pp, int *a, int *b)     /* changes the CALLER's pointer */
{
    *pp = (*a > *b) ? a : b;
}

int main(void)
{
    int x = 5;
    int *p = &x;
    int **pp = &p;

    printf("x = %d, *p = %d, **pp = %d\n", x, *p, **pp);
    **pp = 10;
    printf("after **pp = 10, x = %d\n", x);
    printf("pp = %p, *pp = %p (= p), &x = %p\n", (void *)pp, (void *)*pp, (void *)&x);

    int a = 70, b = 95;
    int *winner = NULL;
    point_to_bigger(&winner, &a, &b);
    printf("winner points to %d\n", *winner);
    return 0;
}
