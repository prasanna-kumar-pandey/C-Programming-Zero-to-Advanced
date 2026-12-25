/* Day 013 · Relational and Logical Operators
 * Short-circuit evaluation in action
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

int check(const char *name, int value)
{
    printf("  evaluating %s\n", name);
    return value;
}

int main(void)
{
    printf("0 && B:\n");
    if (check("A", 0) && check("B", 1)) { }
    printf("1 || B:\n");
    if (check("A", 1) || check("B", 0)) { }

    int n = 10, d = 0;
    if (d != 0 && n / d > 2)                 /* the division is never done */
        printf("big ratio\n");
    else
        printf("Safe: division skipped because d is 0\n");

    printf("!5 = %d, !0 = %d, !!7 = %d\n", !5, !0, !!7);
    return 0;
}
