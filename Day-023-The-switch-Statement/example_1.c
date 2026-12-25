/* Day 023 · The switch Statement
 * A simple calculator with switch
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
// Input: 18 * 4
#include <stdio.h>

int main(void)
{
    double a, b;
    char op;
    printf("Enter expression (e.g. 8 + 2): ");
    scanf("%lf %c %lf", &a, &op, &b);
    printf("\n");

    switch (op) {
    case '+':
        printf("%.2f + %.2f = %.2f\n", a, b, a + b);
        break;
    case '-':
        printf("%.2f - %.2f = %.2f\n", a, b, a - b);
        break;
    case '*':
    case 'x':                                  /* two symbols, same code */
        printf("%.2f * %.2f = %.2f\n", a, b, a * b);
        break;
    case '/':
        if (b == 0)
            printf("Error: division by zero\n");
        else
            printf("%.2f / %.2f = %.2f\n", a, b, a / b);
        break;
    default:
        printf("Unknown operator '%c'\n", op);
    }
    return 0;
}
