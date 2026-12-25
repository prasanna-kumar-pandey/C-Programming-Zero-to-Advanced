/* Day 014 · Assignment, Increment and Decrement Operators
 * A running total and counter
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
// Input: 45 60 75 -1
#include <stdio.h>

int main(void)
{
    int reading, count = 0, sum = 0;
    printf("Enter power readings in W (-1 to stop): ");
    while (scanf("%d", &reading) == 1 && reading != -1) {
        sum += reading;
        count++;
    }
    printf("\n%d readings, total = %d W", count, sum);
    if (count > 0)
        printf(", average = %.2f W", (double)sum / count);
    printf("\n");
    return 0;
}
