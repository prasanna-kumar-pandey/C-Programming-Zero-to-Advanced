/* Day 095 · Static and Dynamic Libraries — Library part 1 */
#include <math.h>
#include "eng.h"

const char *eng_version(void) { return "1.0.0"; }

double eng_circle_area(double radius_mm)
{
    return acos(-1.0) * radius_mm * radius_mm;
}
