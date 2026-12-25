/* Day 009 · Constants and Literals
 * #define, const and enum constants
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

#define PI 3.14159265
#define MAX_MARKS 100

enum { DAYS_IN_WEEK = 7, MONTHS_IN_YEAR = 12 };

int main(void)
{
    const double GRAVITY = 9.81;          /* m/s^2 */
    const int FREQUENCY_HZ = 50;          /* Indian grid frequency */

    double radius = 0.5;
    printf("Area of circle   : %.4f\n", PI * radius * radius);
    printf("Weight of 70 kg  : %.1f N\n", 70 * GRAVITY);
    printf("Time period      : %.3f s\n", 1.0 / FREQUENCY_HZ);
    printf("Max marks        : %d\n", MAX_MARKS);
    printf("Hours in a week  : %d\n", DAYS_IN_WEEK * 24);

    int monthly_bills[MONTHS_IN_YEAR] = {0};   /* enum constant as an array size */
    printf("Months stored    : %zu\n", sizeof monthly_bills / sizeof monthly_bills[0]);

    /* GRAVITY = 10;   error: assignment of read-only variable 'GRAVITY' */
    return 0;
}
