/* Day 093 · Building Projects with Make and Makefiles — Sensor module (simulated data) */
#include <math.h>
#include "sensor.h"

int sensor_read_day(double *out, int max)
{
    const double PI = acos(-1.0);
    int n = max < 24 ? max : 24;
    for (int h = 0; h < n; h++)
        out[h] = 27.0 + 6.0 * sin((h - 9) * PI / 12);   /* coolest near 3 am, warmest near 3 pm */
    return n;
}
