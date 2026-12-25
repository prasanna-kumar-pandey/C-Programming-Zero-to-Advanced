/* Day 032 · Functions: Definition, Declaration and Calling
 * Reusable engineering functions
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <math.h>

double power_dc(double volts, double amps)       { return volts * amps; }
double resistance_series(double r1, double r2)   { return r1 + r2; }
double resistance_parallel(double r1, double r2) { return r1 * r2 / (r1 + r2); }

double three_phase_power(double line_volts, double line_amps, double pf)
{
    return sqrt(3.0) * line_volts * line_amps * pf;
}

double celsius_to_fahrenheit(double c) { return c * 9.0 / 5.0 + 32; }

int main(void)
{
    printf("DC power 12 V x 2.5 A       = %.2f W\n", power_dc(12, 2.5));
    printf("100 + 220 ohm in series     = %.2f ohm\n", resistance_series(100, 220));
    printf("100 || 220 ohm in parallel  = %.2f ohm\n", resistance_parallel(100, 220));
    printf("3-phase 415 V, 20 A, pf 0.85 = %.2f kW\n", three_phase_power(415, 20, 0.85) / 1000);
    printf("Transformer oil at 85 C     = %.1f F\n", celsius_to_fahrenheit(85));
    return 0;
}
