/* Day 022 · Else-If Ladder and Nested if
 * Grade calculator with an else-if ladder
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
// Input: 78.5
#include <stdio.h>

int main(void)
{
    double percent;
    printf("Enter percentage: ");
    scanf("%lf", &percent);

    char grade;
    if (percent < 0 || percent > 100) {
        printf("\nInvalid percentage\n");
        return 1;
    } else if (percent >= 90) {
        grade = 'O';
    } else if (percent >= 80) {
        grade = 'A';
    } else if (percent >= 70) {
        grade = 'B';
    } else if (percent >= 60) {
        grade = 'C';
    } else if (percent >= 40) {
        grade = 'D';
    } else {
        grade = 'F';
    }
    printf("\nGrade: %c\n", grade);
    return 0;
}
