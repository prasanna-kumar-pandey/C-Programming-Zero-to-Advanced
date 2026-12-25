/* Day 063 · void Pointers, const Pointers and Common Pointer Bugs
 * const with pointers
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

int sum(const int *a, int n)         /* the function promises not to change a[] */
{
    int s = 0;
    for (int i = 0; i < n; i++) s += a[i];
    /* a[0] = 0;   error: assignment of read-only location */
    return s;
}

int main(void)
{
    int x = 1, y = 2;

    const int *p1 = &x;     /* data is read-only through p1, pointer can move */
    p1 = &y;
    /* *p1 = 5;    error */

    int *const p2 = &x;     /* pointer is fixed, data can change */
    *p2 = 50;
    /* p2 = &y;    error */

    const int *const p3 = &y;   /* nothing can change */
    printf("*p1 = %d, x = %d, *p3 = %d\n", *p1, x, *p3);

    int data[] = {1, 2, 3, 4};
    printf("sum = %d\n", sum(data, 4));
    return 0;
}
