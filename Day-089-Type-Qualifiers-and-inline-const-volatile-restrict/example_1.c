/* Day 089 · Type Qualifiers and inline: const, volatile, restrict
 * const in practice: lookup tables and read-only parameters
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

/* A constant table: on a microcontroller it can stay in flash memory */
static const unsigned char sine_table[16] = {
    128, 177, 218, 245, 255, 245, 218, 177, 128, 79, 38, 11, 0, 11, 38, 79
};

static const char *const phase_names[3] = {"R", "Y", "B"};   /* const pointers to const text */

double peak(const double *samples, int n)       /* promises not to change the samples */
{
    double p = samples[0];
    for (int i = 1; i < n; i++)
        if (samples[i] > p) p = samples[i];
    return p;
}

int main(void)
{
    printf("8-bit sine table for a DAC:");
    for (int i = 0; i < 16; i++) printf(" %d", sine_table[i]);
    printf("\n");

    double v[3][4] = {{230, 325, 0, -325}, {231, 320, 5, -321}, {229, 330, -2, -329}};
    for (int ph = 0; ph < 3; ph++)
        printf("phase %s peak = %.0f V\n", phase_names[ph], peak(v[ph], 4));
    return 0;
}
