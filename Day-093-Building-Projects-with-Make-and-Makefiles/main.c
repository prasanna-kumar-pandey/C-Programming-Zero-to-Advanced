/* Day 093 · Building Projects with Make and Makefiles
 * The program: a small sensor statistics app
 */
// Compile: gcc main.c stats.c sensor.c -o sensor_app -lm
// Run: ./sensor_app
// Or simply run: make      (uses the Makefile in this folder)
#include <stdio.h>
#include "stats.h"
#include "sensor.h"

int main(void)
{
    double samples[24];
    int n = sensor_read_day(samples, 24);
    printf("readings: %d\n", n);
    printf("mean %.2f, min %.2f, max %.2f, std dev %.3f\n",
           stats_mean(samples, n), stats_min(samples, n), stats_max(samples, n), stats_stddev(samples, n));
    return 0;
}
