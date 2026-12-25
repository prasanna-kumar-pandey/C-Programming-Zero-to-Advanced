/* Day 057 · Pointer Arithmetic
 * *p++, (*p)++ and walking with two pointers
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

int main(void)
{
    int a[] = {1, 2, 3, 4};
    int *p = a;

    int x = *p++;          /* x = 1, p now at a[1] */
    printf("x = *p++   -> x = %d, now *p = %d\n", x, *p);
    int y = (*p)++;        /* y = 2, a[1] becomes 3 */
    printf("y = (*p)++ -> y = %d, a[1] = %d\n", y, a[1]);
    int z = *++p;          /* p moves to a[2], z = 3 */
    printf("z = *++p   -> z = %d\n", z);

    /* reverse an array with two pointers moving towards each other */
    int b[] = {11, 22, 33, 44, 55, 66};
    int *left = b, *right = b + 5;
    while (left < right) {
        int t = *left; *left = *right; *right = t;
        left++;
        right--;
    }
    printf("reversed:");
    for (int *it = b; it < b + 6; it++) printf(" %d", *it);
    printf("\n");
    return 0;
}
