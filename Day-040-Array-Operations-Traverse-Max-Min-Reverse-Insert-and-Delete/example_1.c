/* Day 040 · Array Operations: Traverse, Max, Min, Reverse, Insert and Delete
 * Sum, average, max, min and their positions
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

int main(void)
{
    double load_kw[] = {42.5, 38.0, 55.2, 61.8, 47.3, 29.9, 58.1};
    int n = sizeof load_kw / sizeof load_kw[0];

    double sum = 0, max = load_kw[0], min = load_kw[0];
    int max_at = 0, min_at = 0;
    for (int i = 0; i < n; i++) {
        sum += load_kw[i];
        if (load_kw[i] > max) { max = load_kw[i]; max_at = i; }
        if (load_kw[i] < min) { min = load_kw[i]; min_at = i; }
    }
    double avg = sum / n;
    printf("Hourly load: total %.1f kWh, average %.2f kW\n", sum, avg);
    printf("Peak %.1f kW at hour %d, minimum %.1f kW at hour %d\n", max, max_at, min, min_at);
    printf("Load factor = average / peak = %.3f\n", avg / max);

    int above = 0;
    for (int i = 0; i < n; i++)
        if (load_kw[i] > avg) above++;
    printf("%d hours were above average\n", above);
    return 0;
}
