/* Day 032 · Functions: Definition, Declaration and Calling
 * The four kinds of functions
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

void print_line(void);                 /* no arguments, no return value  */
void print_stars(int n);               /* argument, no return value      */
int  get_default_marks(void);          /* no arguments, returns a value   */
int  max(int a, int b);                /* arguments and a return value    */

int main(void)
{
    print_line();
    print_stars(10);
    printf("Default marks: %d\n", get_default_marks());
    printf("max(17, 42) = %d\n", max(17, 42));
    printf("max of three = %d\n", max(max(5, 19), 12));   /* a call inside a call */
    print_line();
    return 0;
}

void print_line(void)
{
    printf("------------------------------\n");
}

void print_stars(int n)
{
    for (int i = 0; i < n; i++)
        putchar('*');
    putchar('\n');
}

int get_default_marks(void)
{
    return 40;
}

int max(int a, int b)
{
    return a > b ? a : b;
}
