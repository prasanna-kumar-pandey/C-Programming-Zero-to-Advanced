/* Day 024 · The while Loop
 * Sentinel loop and input validation
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
// Input: 150
// Input: -20
// Input: 85
// Input: 60
// Input: 0
#include <stdio.h>

int main(void)
{
    int marks, count = 0, total = 0, max = -1;

    printf("Enter marks (0 to stop):\n");
    while (scanf("%d", &marks) == 1 && marks != 0) {
        if (marks < 0 || marks > 100) {
            printf("  %d is invalid, ignored\n", marks);
            continue;                       /* skip to the next input */
        }
        count++;
        total += marks;
        if (marks > max) max = marks;
    }

    if (count > 0)
        printf("Valid entries: %d, average: %.2f, highest: %d\n", count, (double)total / count, max);
    else
        printf("No valid marks entered\n");
    return 0;
}
