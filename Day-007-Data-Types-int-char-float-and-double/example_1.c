/* Day 007 · Data Types: int, char, float and double
 * The basic types, their sizes and values
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>
#include <stdbool.h>

int main(void)
{
    char   section = 'B';
    int    roll = 62;
    float  cgpa = 8.75f;           /* f suffix: a float literal */
    double pi = 3.141592653589793;
    bool   passed = true;

    printf("char   : %c  (size %zu byte)\n", section, sizeof section);
    printf("int    : %d  (size %zu bytes)\n", roll, sizeof roll);
    printf("float  : %f  (size %zu bytes)\n", cgpa, sizeof cgpa);
    printf("double : %.15f  (size %zu bytes)\n", pi, sizeof pi);
    printf("bool   : %d  (size %zu byte)\n", passed, sizeof passed);
    return 0;
}
