/* Day 006 · Variables: Declaration, Initialization and Assignment
 * Declare, initialize, assign and print
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

int total_students;          /* global: automatically 0 */

int main(void)
{
    int marks = 85;          /* declaration with initialization */
    float percentage;        /* declaration only */
    char grade = 'A';

    percentage = marks / 100.0f * 100;   /* assignment */
    printf("Marks: %d\n", marks);
    printf("Percentage: %.1f\n", percentage);
    printf("Grade: %c\n", grade);
    printf("Global total_students starts at: %d\n", total_students);

    marks = marks + 5;       /* the old value is replaced */
    printf("Marks after grace: %d\n", marks);
    return 0;
}
