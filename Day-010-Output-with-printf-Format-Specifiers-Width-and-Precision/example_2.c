/* Day 010 · Output with printf: Format Specifiers, Width and Precision
 * Width, precision and alignment: a neat table
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

int main(void)
{
    printf("%-12s|%8s|%10s\n", "Subject", "Marks", "Percent");
    printf("------------+--------+----------\n");
    printf("%-12s|%8d|%9.2f%%\n", "Maths", 88, 88.0);
    printf("%-12s|%8d|%9.2f%%\n", "Physics", 7, 7.0);
    printf("%-12s|%8d|%9.2f%%\n", "Circuits", 92, 92.0);

    printf("\nZero padding: roll no %05d\n", 62);
    printf("Always a sign: %+d and %+d\n", 15, -15);
    printf("First 4 letters: %.4s\n", "Electrical");
    printf("Width from a variable: [%*d]\n", 6, 42);
    printf("Pi to 2, 4 and 8 places: %.2f %.4f %.8f\n", 3.14159265, 3.14159265, 3.14159265);
    return 0;
}
