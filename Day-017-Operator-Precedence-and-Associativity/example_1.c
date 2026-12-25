/* Day 017 · Operator Precedence and Associativity
 * Evaluating expressions step by step
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

int main(void)
{
    int a = 10, b = 4, c = 3;

    printf("a + b * c       = %d   (b*c first: 10 + 12)\n", a + b * c);
    printf("(a + b) * c     = %d\n", (a + b) * c);
    printf("a - b - c       = %d    (left to right: (10-4)-3)\n", a - b - c);
    printf("a / b * c       = %d    (left to right: (10/4)*3 = 2*3)\n", a / b * c);
    printf("a %% b + c * 2   = %d    (2 + 6)\n", a % b + c * 2);
    printf("a > b && b > c  = %d    (relational before &&)\n", a > b && b > c);
    printf("-a * b          = %d  (unary minus first)\n", -a * b);

    int x, y, z;
    x = y = z = 5;               /* assignment is right to left */
    printf("x = y = z = 5   -> %d %d %d\n", x, y, z);
    return 0;
}
