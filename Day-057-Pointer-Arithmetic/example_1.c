/* Day 057 · Pointer Arithmetic
 * Moving a pointer through an array
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

int main(void)
{
    int a[5] = {10, 20, 30, 40, 50};
    int *p = a;                          /* same as &a[0] */

    for (int i = 0; i < 5; i++)
        printf("p + %d = %p, *(p + %d) = %d\n", i, (void *)(p + i), i, *(p + i));

    double d[3] = {1.5, 2.5, 3.5};
    double *q = d;
    printf("\nint pointer step: %td bytes, double pointer step: %td bytes\n",
           (char *)(p + 1) - (char *)p, (char *)(q + 1) - (char *)q);

    int *end = a + 5;                    /* one past the last element: may be compared, not dereferenced */
    printf("elements between a and end: %td\n", end - a);
    return 0;
}
