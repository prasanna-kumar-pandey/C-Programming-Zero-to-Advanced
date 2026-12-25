/* Day 095 · Static and Dynamic Libraries — Library part 2 */
#include <math.h>
#include "eng.h"

double eng_kw_to_hp(double kw)     { return kw * 1000.0 / 745.7; }
double eng_rms_to_peak(double rms) { return rms * sqrt(2.0); }
