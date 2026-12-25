/* Day 002 · Setup: Installing a C Compiler and an Editor
 * Warnings catch mistakes: compile this with -Wall
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

int main(void)
{
    int marks = 85;
    /* The line below is correct. Try changing %d to %f and compile with -Wall:
       gcc warns "format '%f' expects argument of type 'double', but argument 2 has type 'int'".
       Without -Wall the program would silently print garbage. */
    printf("Marks: %d\n", marks);

    /* Another classic: = instead of == inside if.  "if (marks = 100)" gives a warning
       "suggest parentheses around assignment used as truth value". */
    if (marks == 100)
        printf("Full marks!\n");
    else
        printf("Not full marks.\n");
    return 0;
}
