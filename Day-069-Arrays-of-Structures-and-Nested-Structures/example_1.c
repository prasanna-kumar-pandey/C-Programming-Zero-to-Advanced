/* Day 069 · Arrays of Structures and Nested Structures
 * A class register: array of structures
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

struct Student {
    int roll;
    char name[20];
    int marks[3];
    double percent;
};

int main(void)
{
    struct Student cls[5] = {
        {1, "Aditya", {78, 85, 92}, 0},
        {2, "Bhumi",  {91, 88, 95}, 0},
        {3, "Chetan", {55, 62, 48}, 0},
        {4, "Deepa",  {82, 79, 88}, 0},
        {5, "Eshan",  {35, 41, 39}, 0},
    };
    int n = sizeof cls / sizeof cls[0];

    for (int i = 0; i < n; i++) {
        int total = 0;
        for (int s = 0; s < 3; s++) total += cls[i].marks[s];
        cls[i].percent = total / 3.0;
    }

    int top = 0;
    printf("%-4s %-8s %6s  %s\n", "Roll", "Name", "Pct", "Result");
    for (int i = 0; i < n; i++) {
        printf("%-4d %-8s %6.2f  %s\n", cls[i].roll, cls[i].name, cls[i].percent,
               cls[i].percent >= 40 ? "PASS" : "FAIL");
        if (cls[i].percent > cls[top].percent) top = i;
    }
    printf("Topper: %s (%.2f%%)\n", cls[top].name, cls[top].percent);
    return 0;
}
