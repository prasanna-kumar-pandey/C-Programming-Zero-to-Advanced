/* Day 012 · Arithmetic Operators, Integer Division and Modulus
 * Converting seconds and rupees with / and %
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

int main(void)
{
    int total_seconds = 100000;
    int days    = total_seconds / 86400;
    int hours   = total_seconds % 86400 / 3600;
    int minutes = total_seconds % 3600 / 60;
    int seconds = total_seconds % 60;
    printf("%d seconds = %d days %d h %d min %d s\n", total_seconds, days, hours, minutes, seconds);

    int amount = 2780;
    printf("\nRs %d in notes:\n", amount);
    int notes[] = {2000, 500, 200, 100, 50, 20, 10};
    for (int i = 0; i < 7; i++) {
        if (amount / notes[i] > 0)
            printf("  %4d x %d\n", notes[i], amount / notes[i]);
        amount %= notes[i];
    }
    return 0;
}
