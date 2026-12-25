/* Day 005 · Building Blocks: Character Set, Tokens, Keywords, Identifiers and Comments
 * Valid and invalid identifiers
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

int main(void)
{
    int marks = 90;
    int Marks = 75;          /* different from marks: C is case-sensitive */
    int total_marks = marks + Marks;
    int _count = 1;
    int student2 = 2;
    /* int 2student = 2;    invalid: starts with a digit       */
    /* int total marks;     invalid: contains a space          */
    /* int float = 3;       invalid: float is a keyword        */
    /* int max-value = 9;   invalid: '-' is the minus operator */

    printf("marks=%d Marks=%d total_marks=%d _count=%d student2=%d\n",
           marks, Marks, total_marks, _count, student2);
    return 0;
}
