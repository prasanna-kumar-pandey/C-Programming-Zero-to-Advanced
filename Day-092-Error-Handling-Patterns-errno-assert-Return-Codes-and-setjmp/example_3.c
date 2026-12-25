/* Day 092 · Error Handling Patterns: errno, assert, Return Codes and setjmp
 * setjmp/longjmp as a simple exception mechanism
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <setjmp.h>

static jmp_buf on_error;

double divide(double a, double b)
{
    if (b == 0)
        longjmp(on_error, 1);          /* jump back to setjmp with code 1 */
    return a / b;
}

double compute(double x)
{
    return divide(100, x) + divide(50, x - 2);   /* deep inside, an error can happen */
}

int main(void)
{
    double inputs[] = {4, 2, 5};
    for (int i = 0; i < 3; i++) {
        if (setjmp(on_error) == 0) {   /* returns 0 the first time */
            printf("compute(%.0f) = %.2f\n", inputs[i], compute(inputs[i]));
        } else {                       /* returns 1 after longjmp */
            printf("compute(%.0f) failed: division by zero\n", inputs[i]);
        }
    }
    return 0;
}
