/* Day 041 · Arrays and Functions
 * The caller provides the output array
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

/* Writes the moving average of window k into out[]; returns how many values were written */
int moving_average(const double in[], int n, int k, double out[])
{
    int count = 0;
    for (int i = 0; i + k <= n; i++) {
        double sum = 0;
        for (int j = i; j < i + k; j++)
            sum += in[j];
        out[count++] = sum / k;
    }
    return count;
}

/* Copies only the values above a threshold; returns the new count */
int filter_above(const double in[], int n, double limit, double out[])
{
    int m = 0;
    for (int i = 0; i < n; i++)
        if (in[i] > limit)
            out[m++] = in[i];
    return m;
}

int main(void)
{
    double current[] = {4.1, 4.4, 5.0, 7.9, 5.2, 4.8, 4.6, 9.3};
    double smooth[8], spikes[8];

    int m = moving_average(current, 8, 3, smooth);
    printf("3-point moving average:");
    for (int i = 0; i < m; i++) printf(" %.2f", smooth[i]);

    int s = filter_above(current, 8, 7.0, spikes);
    printf("\nSpikes above 7 A (%d):", s);
    for (int i = 0; i < s; i++) printf(" %.1f", spikes[i]);
    printf("\n");
    return 0;
}
