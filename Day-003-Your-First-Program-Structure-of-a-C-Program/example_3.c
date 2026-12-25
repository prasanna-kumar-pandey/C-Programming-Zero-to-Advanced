/* Day 003 · Your First Program: Structure of a C Program
 * Printing a simple pattern and a box
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

int main(void)
{
    printf("*\n");
    printf("**\n");
    printf("***\n");
    printf("****\n\n");

    printf("+----------------------+\n");
    printf("|   SEMESTER RESULT    |\n");
    printf("+----------------------+\n");
    printf("| Maths      |   88    |\n");
    printf("| Circuits   |   92    |\n");
    printf("+----------------------+\n");
    return 0;
}
