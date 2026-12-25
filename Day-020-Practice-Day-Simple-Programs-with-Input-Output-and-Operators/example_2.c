/* Day 020 · Practice Day: Simple Programs with Input, Output and Operators
 * Gross salary from basic pay
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
// Input: 45000
#include <stdio.h>

int main(void)
{
    double basic;
    printf("Basic salary: ");
    scanf("%lf", &basic);

    double hra = 0.20 * basic;     /* house rent allowance */
    double da  = 0.42 * basic;     /* dearness allowance */
    double pf  = 0.12 * basic;     /* provident fund (deduction) */
    double gross = basic + hra + da;

    printf("\n%-15s %10.2f\n", "Basic", basic);
    printf("%-15s %10.2f\n", "HRA (20%)", hra);
    printf("%-15s %10.2f\n", "DA (42%)", da);
    printf("%-15s %10.2f\n", "Gross", gross);
    printf("%-15s %10.2f\n", "PF (12%)", pf);
    printf("%-15s %10.2f\n", "Net salary", gross - pf);
    return 0;
}
