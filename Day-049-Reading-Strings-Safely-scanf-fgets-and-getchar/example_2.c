/* Day 049 · Reading Strings Safely: scanf, fgets and getchar
 * Reading a number and then a line correctly
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
// Input: 3
// Input: Electrical Machines
#include <stdio.h>
#include <string.h>

int main(void)
{
    char buffer[100];
    int semester;

    /* Read every line with fgets, convert numbers with sscanf */
    printf("Semester: ");
    if (fgets(buffer, sizeof buffer, stdin) == NULL || sscanf(buffer, "%d", &semester) != 1) {
        printf("\nInvalid semester\n");
        return 1;
    }

    char subject[60];
    printf("Favourite subject: ");
    if (fgets(subject, sizeof subject, stdin) == NULL) return 1;
    subject[strcspn(subject, "\n")] = '\0';

    printf("\nSemester %d, favourite subject: %s\n", semester, subject);
    return 0;
}
