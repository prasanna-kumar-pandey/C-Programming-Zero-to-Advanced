/* Day 020 · Practice Day: Simple Programs with Input, Output and Operators
 * Ohm's law and power for a resistor network
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
// Input: 12 100 220
#include <stdio.h>

int main(void)
{
    double V, R1, R2;
    printf("Supply voltage and two resistances (ohm): ");
    scanf("%lf %lf %lf", &V, &R1, &R2);

    double Rs = R1 + R2;
    double Rp = R1 * R2 / (R1 + R2);

    printf("\nSeries  : R = %.2f ohm, I = %.4f A, P = %.4f W\n", Rs, V / Rs, V * V / Rs);
    printf("Parallel: R = %.2f ohm, I = %.4f A, P = %.4f W\n", Rp, V / Rp, V * V / Rp);
    printf("Voltage across R1 in series: %.3f V (voltage divider)\n", V * R1 / Rs);
    return 0;
}
