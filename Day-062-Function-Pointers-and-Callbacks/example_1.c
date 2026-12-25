/* Day 062 · Function Pointers and Callbacks
 * Pointers to functions and a dispatch table
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

double add(double a, double b) { return a + b; }
double sub(double a, double b) { return a - b; }
double mul(double a, double b) { return a * b; }
double divi(double a, double b) { return b != 0 ? a / b : 0; }

typedef double (*Operation)(double, double);

int main(void)
{
    Operation op = add;
    printf("op(2, 3) = %.1f\n", op(2, 3));
    op = mul;
    printf("op(2, 3) = %.1f\n", op(2, 3));

    Operation table[] = {add, sub, mul, divi};     /* dispatch table */
    const char *symbols = "+-*/";
    for (int i = 0; i < 4; i++)
        printf("12 %c 4 = %.2f\n", symbols[i], table[i](12, 4));
    return 0;
}
