/* Day 004 · How a C Program is Built: Preprocessing, Compiling, Assembling, Linking
 * Building a program from two source files (separate compilation)
 */
// Compile: gcc example_2.c helper.c -o example_2
// Run: ./example_2
// Step by step: gcc -c example_2.c ; gcc -c helper.c ; gcc example_2.o helper.o -o example_2
#include <stdio.h>

int add(int a, int b);      /* declared here, defined in helper.c */

int main(void)
{
    printf("7 + 5 = %d\n", add(7, 5));
    return 0;
}
