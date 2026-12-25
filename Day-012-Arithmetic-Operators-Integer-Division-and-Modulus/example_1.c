/* Day 012 · Arithmetic Operators, Integer Division and Modulus
 * All arithmetic operators and integer vs. real division
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

int main(void)
{
    int a = 17, b = 5;
    printf("a + b = %d\n", a + b);
    printf("a - b = %d\n", a - b);
    printf("a * b = %d\n", a * b);
    printf("a / b = %d   (integer division)\n", a / b);
    printf("a %% b = %d   (remainder)\n", a % b);
    printf("a / 5.0 = %.2f (real division)\n", a / 5.0);
    printf("(double)a / b = %.2f\n", (double)a / b);

    printf("\nSigns: -7 / 2 = %d, -7 %% 3 = %d, 7 %% -3 = %d\n", -7 / 2, -7 % 3, 7 % -3);

    int total_marks = 437, subjects = 5;
    printf("\nWrong average: %d\n", total_marks / subjects);
    printf("Right average: %.2f\n", (double)total_marks / subjects);
    return 0;
}
