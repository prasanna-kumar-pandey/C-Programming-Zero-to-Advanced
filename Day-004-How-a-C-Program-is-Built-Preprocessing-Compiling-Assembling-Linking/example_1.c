/* Day 004 · How a C Program is Built: Preprocessing, Compiling, Assembling, Linking
 * A program to inspect with -E, -S and -c
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
// Try:  gcc -E example_1.c | tail -20     (after preprocessing: the macro is replaced, comments gone)
//       gcc -S example_1.c                (creates example_1.s: assembly)
//       gcc -c example_1.c                (creates example_1.o: object file)
//       gcc example_1.o -o example_1      (links it into a program)
#include <stdio.h>

#define PI 3.14159        /* replaced by the preprocessor */

int main(void)
{
    double r = 2.0;
    /* this comment disappears after preprocessing */
    printf("Area of a circle with radius %.1f = %.4f\n", r, PI * r * r);
    return 0;
}
