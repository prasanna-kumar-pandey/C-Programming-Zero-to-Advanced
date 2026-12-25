/* Day 058 · Pointers and Arrays
 * Four ways to access array elements
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

int main(void)
{
    int a[4] = {5, 10, 15, 20};
    int *p = a;

    for (int i = 0; i < 4; i++)
        printf("a[%d] = %2d, *(a+%d) = %2d, p[%d] = %2d, *(p+%d) = %2d\n",
               i, a[i], i, *(a + i), i, p[i], i, *(p + i));

    printf("2[a] = %d  (legal but confusing!)\n", 2[a]);
    printf("a = %p, &a[0] = %p\n", (void *)a, (void *)&a[0]);
    return 0;
}
