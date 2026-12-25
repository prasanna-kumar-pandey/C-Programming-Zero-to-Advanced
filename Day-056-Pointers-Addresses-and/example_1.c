/* Day 056 · Pointers: Addresses, & and *
 * Address, pointer, dereference
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

int main(void)
{
    int marks = 85;
    int *p = &marks;

    printf("marks   = %d\n", marks);
    printf("&marks  = %p\n", (void *)&marks);
    printf("p       = %p (same address)\n", (void *)p);
    printf("*p      = %d (value at that address)\n", *p);
    printf("&p      = %p (where the pointer itself lives)\n", (void *)&p);

    *p = 90;                                  /* write through the pointer */
    printf("after *p = 90, marks = %d\n", marks);

    (*p)++;                                   /* parentheses needed: *p++ would move the pointer */
    printf("after (*p)++, marks = %d\n", marks);
    return 0;
}
