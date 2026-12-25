/* Day 022 · Else-If Ladder and Nested if
 * Electricity bill with slab rates
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
// Input: 340
#include <stdio.h>

int main(void)
{
    int units;
    printf("Units consumed: ");
    scanf("%d", &units);

    double energy;
    if (units <= 100)
        energy = units * 3.50;
    else if (units <= 200)
        energy = 100 * 3.50 + (units - 100) * 4.50;
    else if (units <= 400)
        energy = 100 * 3.50 + 100 * 4.50 + (units - 200) * 6.00;
    else
        energy = 100 * 3.50 + 100 * 4.50 + 200 * 6.00 + (units - 400) * 7.50;

    double fixed = 80.0, duty = 0.05 * energy;
    printf("\nEnergy charge : %8.2f\n", energy);
    printf("Fixed charge  : %8.2f\n", fixed);
    printf("Duty (5%%)     : %8.2f\n", duty);
    printf("Total bill    : %8.2f\n", energy + fixed + duty);
    return 0;
}
