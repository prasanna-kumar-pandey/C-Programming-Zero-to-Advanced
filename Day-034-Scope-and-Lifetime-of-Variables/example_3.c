/* Day 034 · Scope and Lifetime of Variables
 * Lifetime: automatic vs. static local variables
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

void visit(void)
{
    int automatic = 0;          /* created fresh on every call */
    static int total = 0;       /* created once, keeps its value between calls */
    automatic++;
    total++;
    printf("automatic = %d, static total = %d\n", automatic, total);
}

int next_id(void)               /* a typical use of static: a generator */
{
    static int id = 1000;
    return ++id;
}

int main(void)
{
    for (int i = 0; i < 3; i++)
        visit();
    /* Call next_id() in separate statements: the order in which the arguments
       of ONE printf call are evaluated is unspecified (gcc goes right to left). */
    int first = next_id();
    int second = next_id();
    int third = next_id();
    printf("IDs: %d %d %d\n", first, second, third);
    return 0;
}
