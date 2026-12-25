/* Day 014 · Assignment, Increment and Decrement Operators
 * Compound assignment operators
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

int main(void)
{
    int balance = 1000;
    printf("Start balance       : %d\n", balance);
    balance += 500;   printf("After deposit (+=)  : %d\n", balance);
    balance -= 200;   printf("After withdraw (-=) : %d\n", balance);
    balance *= 2;     printf("Doubled (*=)        : %d\n", balance);
    balance /= 3;     printf("Divided by 3 (/=)   : %d\n", balance);
    balance %= 100;   printf("Remainder (%%=)      : %d\n", balance);

    int a, b, c;
    a = b = c = 7;            /* chained assignment, right to left */
    printf("a = %d, b = %d, c = %d\n", a, b, c);
    return 0;
}
