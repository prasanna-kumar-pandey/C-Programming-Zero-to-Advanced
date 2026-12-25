/* Day 093 · Building Projects with Make and Makefiles — Statistics module */
#include <math.h>
#include "stats.h"

double stats_mean(const double *x, int n)
{
    double s = 0;
    for (int i = 0; i < n; i++) s += x[i];
    return n ? s / n : 0;
}

double stats_min(const double *x, int n)
{
    double m = x[0];
    for (int i = 1; i < n; i++) if (x[i] < m) m = x[i];
    return m;
}

double stats_max(const double *x, int n)
{
    double m = x[0];
    for (int i = 1; i < n; i++) if (x[i] > m) m = x[i];
    return m;
}

double stats_stddev(const double *x, int n)
{
    double m = stats_mean(x, n), s = 0;
    for (int i = 0; i < n; i++) s += (x[i] - m) * (x[i] - m);
    return n ? sqrt(s / n) : 0;
}
