/* Day 013 · Relational and Logical Operators
 * Logical operators: eligibility checks
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
// Input: 82 8.1 0
#include <stdio.h>

int main(void)
{
    int attendance;
    double cgpa;
    int has_backlog;

    printf("Attendance %%, CGPA and backlog (1/0): ");
    scanf("%d %lf %d", &attendance, &cgpa, &has_backlog);

    int can_sit_exam = attendance >= 75;
    int placement_eligible = cgpa >= 7.0 && !has_backlog;
    int scholarship = cgpa >= 9.0 || (cgpa >= 8.0 && attendance >= 90);

    printf("\nCan sit the exam      : %s\n", can_sit_exam ? "Yes" : "No");
    printf("Placement eligible    : %s\n", placement_eligible ? "Yes" : "No");
    printf("Scholarship           : %s\n", scholarship ? "Yes" : "No");
    return 0;
}
