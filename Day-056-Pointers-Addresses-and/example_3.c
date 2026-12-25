/* Day 056 · Pointers: Addresses, & and *
 * One pointer, many variables
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

int main(void)
{
    int a = 10, b = 20, c = 30;
    int *p;

    p = &a;  *p += 1;          /* a = 11 */
    p = &b;  *p *= 2;          /* b = 40 */
    p = &c;  *p = *p - 5;      /* c = 25 */
    printf("a = %d, b = %d, c = %d\n", a, b, c);

    int *q = p;                /* two pointers to the same variable */
    *q = 100;
    printf("c = %d, *p = %d, *q = %d, p == q: %d\n", c, *p, *q, p == q);
    return 0;
}
