/* Day 068 · Structures: Grouping Related Data
 * Defining, initializing and using a structure
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>
#include <string.h>

struct Student {
    int roll;
    char name[30];
    char branch[10];
    double cgpa;
};

int main(void)
{
    struct Student s1 = {62, "Prasanna", "EE", 8.7};
    struct Student s2 = {.name = "Asha", .cgpa = 9.1, .roll = 15};   /* branch becomes "" */

    strcpy(s2.branch, "CSE");             /* arrays inside need strcpy */
    s1.cgpa += 0.2;

    printf("%-4s %-10s %-6s %s\n", "Roll", "Name", "Branch", "CGPA");
    printf("%-4d %-10s %-6s %.2f\n", s1.roll, s1.name, s1.branch, s1.cgpa);
    printf("%-4d %-10s %-6s %.2f\n", s2.roll, s2.name, s2.branch, s2.cgpa);
    printf("sizeof(struct Student) = %zu bytes\n", sizeof(struct Student));
    return 0;
}
