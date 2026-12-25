/* Day 022 · Else-If Ladder and Nested if
 * Nested if: largest of three and a triangle type
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
// Input: 12 45 30
// Input: 5 5 8
#include <stdio.h>

int main(void)
{
    int a, b, c;
    printf("Three numbers: ");
    scanf("%d %d %d", &a, &b, &c);
    if (a >= b) {
        if (a >= c) printf("\nLargest: %d\n", a);
        else        printf("\nLargest: %d\n", c);
    } else {
        if (b >= c) printf("\nLargest: %d\n", b);
        else        printf("\nLargest: %d\n", c);
    }

    int x, y, z;
    printf("Sides of a triangle: ");
    scanf("%d %d %d", &x, &y, &z);
    if (x + y > z && y + z > x && x + z > y) {
        if (x == y && y == z)
            printf("\nEquilateral triangle\n");
        else if (x == y || y == z || x == z)
            printf("\nIsosceles triangle\n");
        else
            printf("\nScalene triangle\n");
    } else {
        printf("\nThese sides cannot form a triangle\n");
    }
    return 0;
}
