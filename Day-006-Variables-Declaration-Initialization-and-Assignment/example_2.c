/* Day 006 · Variables: Declaration, Initialization and Assignment
 * Swapping two numbers (three ways)
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

int main(void)
{
    int a = 10, b = 20;

    /* 1. with a temporary variable (recommended) */
    int temp = a;
    a = b;
    b = temp;
    printf("After swap 1: a = %d, b = %d\n", a, b);

    /* 2. with + and - (can overflow for big numbers) */
    a = a + b;
    b = a - b;
    a = a - b;
    printf("After swap 2: a = %d, b = %d\n", a, b);

    /* 3. with XOR (fails if both are the same variable) */
    a = a ^ b;
    b = a ^ b;
    a = a ^ b;
    printf("After swap 3: a = %d, b = %d\n", a, b);
    return 0;
}
