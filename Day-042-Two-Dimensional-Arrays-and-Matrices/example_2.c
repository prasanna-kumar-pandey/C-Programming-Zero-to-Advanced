/* Day 042 · Two-Dimensional Arrays and Matrices
 * Marks of students in subjects: a 2D table
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

#define STUDENTS 4
#define SUBJECTS 3

int main(void)
{
    const char *names[STUDENTS] = {"Aditi", "Bharat", "Chirag", "Divya"};
    const char *subjects[SUBJECTS] = {"Maths", "Physics", "Circuits"};
    int marks[STUDENTS][SUBJECTS] = {
        {88, 76, 92},
        {65, 81, 70},
        {93, 89, 95},
        {72, 58, 64}
    };

    printf("%-8s", "Name");
    for (int s = 0; s < SUBJECTS; s++) printf("%9s", subjects[s]);
    printf("%8s\n", "Total");

    int best = 0, best_total = -1;
    for (int i = 0; i < STUDENTS; i++) {
        int total = 0;
        printf("%-8s", names[i]);
        for (int s = 0; s < SUBJECTS; s++) {
            printf("%9d", marks[i][s]);
            total += marks[i][s];
        }
        printf("%8d\n", total);
        if (total > best_total) { best_total = total; best = i; }
    }
    printf("Topper: %s with %d\n", names[best], best_total);

    for (int s = 0; s < SUBJECTS; s++) {
        int hi = 0;
        for (int i = 1; i < STUDENTS; i++)
            if (marks[i][s] > marks[hi][s]) hi = i;
        printf("Highest in %s: %s (%d)\n", subjects[s], names[hi], marks[hi][s]);
    }
    return 0;
}
