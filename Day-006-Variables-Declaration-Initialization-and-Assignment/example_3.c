/* Day 006 · Variables: Declaration, Initialization and Assignment
 * Variables in a small calculation: electricity units
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

int main(void)
{
    int previous_reading = 5120;
    int current_reading = 5298;
    double rate_per_unit = 6.50;

    int units = current_reading - previous_reading;
    double bill = units * rate_per_unit;

    printf("Units consumed : %d\n", units);
    printf("Rate per unit  : Rs %.2f\n", rate_per_unit);
    printf("Bill amount    : Rs %.2f\n", bill);
    return 0;
}
