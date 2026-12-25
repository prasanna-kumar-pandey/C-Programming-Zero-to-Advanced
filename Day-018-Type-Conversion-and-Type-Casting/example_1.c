/* Day 018 · Type Conversion and Type Casting
 * Implicit conversions in expressions and assignments
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

int main(void)
{
    int i = 7;
    double d = 2.5;
    char c = 'A';

    printf("int + double  = %f  (int converted to double)\n", i + d);
    printf("char + int    = %d   (char promoted to int)\n", c + 1);
    printf("int / int     = %d\n", i / 2);
    printf("int / double  = %f\n", i / 2.0);

    int truncated = (int)3.99;          /* explicit: decimals dropped */
    double widened = i;                 /* implicit: 7 -> 7.0 */
    printf("(int)3.99 = %d, widened = %f\n", truncated, widened);

    int big = 300;
    unsigned char small = (unsigned char)big;      /* 300 - 256 = 44 */
    printf("300 stored in unsigned char = %d\n", small);
    return 0;
}
