/* Day 055 · Converting Between Strings and Numbers: sprintf, sscanf, atoi and strtol
 * sscanf: parsing structured text
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

int main(void)
{
    const char *line = "EM01 2025-11-26 14:30 230.4 5.12 0.97";
    char meter[10];
    int y, mo, d, h, mi;
    double volts, amps, pf;

    int n = sscanf(line, "%9s %d-%d-%d %d:%d %lf %lf %lf", meter, &y, &mo, &d, &h, &mi, &volts, &amps, &pf);
    printf("fields read: %d\n", n);
    if (n == 9) {
        printf("meter %s on %02d/%02d/%d at %02d:%02d\n", meter, d, mo, y, h, mi);
        printf("power = %.1f W\n", volts * amps * pf);
    }

    const char *bad = "EM02 not-a-date";
    printf("bad line: %d fields read\n", sscanf(bad, "%9s %d-%d-%d", meter, &y, &mo, &d));
    return 0;
}
