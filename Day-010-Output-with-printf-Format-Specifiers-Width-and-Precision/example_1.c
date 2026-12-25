/* Day 010 · Output with printf: Format Specifiers, Width and Precision
 * All the common format specifiers
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

int main(void)
{
    int n = 255;
    double x = 31415.926535;
    char ch = 'Z';
    char name[] = "Kurukshetra";

    printf("%%d  : %d\n", n);
    printf("%%u  : %u\n", (unsigned)n);
    printf("%%o  : %o\n", n);
    printf("%%x  : %x   %%X : %X   %%#x : %#x\n", n, n, n);
    printf("%%f  : %f\n", x);
    printf("%%e  : %e\n", x);
    printf("%%g  : %g\n", x);
    printf("%%c  : %c\n", ch);
    printf("%%s  : %s\n", name);
    printf("%%p  : %p\n", (void *)&n);
    int count = printf("This sentence has how many characters?\n");
    printf("printf returned %d\n", count);
    return 0;
}
