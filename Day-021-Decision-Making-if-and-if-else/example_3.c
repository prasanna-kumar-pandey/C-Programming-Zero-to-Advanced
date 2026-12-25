/* Day 021 · Decision Making: if and if-else
 * Checking a voltage band and a leap year
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
// Input: 248
// Input: 2024
#include <stdio.h>

int main(void)
{
    int volts;
    printf("Supply voltage: ");
    scanf("%d", &volts);
    if (volts < 207 || volts > 253)          /* 230 V +/- 10% */
        printf("\nWARNING: voltage %d V is outside 207-253 V\n", volts);
    else
        printf("\nVoltage %d V is normal\n", volts);

    int year;
    printf("Year: ");
    scanf("%d", &year);
    if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)
        printf("\n%d is a leap year\n", year);
    else
        printf("\n%d is not a leap year\n", year);
    return 0;
}
