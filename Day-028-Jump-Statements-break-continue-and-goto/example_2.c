/* Day 028 · Jump Statements: break, continue and goto
 * continue: skip some values
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

int main(void)
{
    printf("Numbers 1-20 that are not multiples of 3: ");
    for (int i = 1; i <= 20; i++) {
        if (i % 3 == 0)
            continue;              /* skip multiples of 3 */
        printf("%d ", i);
    }
    printf("\n");

    double readings[] = {12.5, -1, 13.1, 999, 12.9, -1, 13.4};   /* -1 and 999: sensor errors */
    double sum = 0;
    int valid = 0;
    for (int i = 0; i < 7; i++) {
        if (readings[i] < 0 || readings[i] > 100) {
            printf("Skipping bad reading %.1f\n", readings[i]);
            continue;
        }
        sum += readings[i];
        valid++;
    }
    printf("Average of %d valid readings: %.2f\n", valid, sum / valid);
    return 0;
}
