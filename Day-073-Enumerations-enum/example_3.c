/* Day 073 · Enumerations: enum
 * Error codes with enum and a message table
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

typedef enum {
    ERR_NONE = 0,
    ERR_OVERVOLTAGE,
    ERR_UNDERVOLTAGE,
    ERR_OVERCURRENT,
    ERR_COUNT
} ErrorCode;

static const char *messages[ERR_COUNT] = {
    [ERR_NONE] = "all good",
    [ERR_OVERVOLTAGE] = "voltage too high",
    [ERR_UNDERVOLTAGE] = "voltage too low",
    [ERR_OVERCURRENT] = "current above rating",
};

ErrorCode check(double volts, double amps)
{
    if (volts > 253) return ERR_OVERVOLTAGE;
    if (volts < 207) return ERR_UNDERVOLTAGE;
    if (amps > 32)   return ERR_OVERCURRENT;
    return ERR_NONE;
}

int main(void)
{
    double tests[][2] = {{230, 10}, {260, 5}, {199, 8}, {231, 40}};
    for (int i = 0; i < 4; i++) {
        ErrorCode e = check(tests[i][0], tests[i][1]);
        printf("%.0f V, %.0f A -> error %d: %s\n", tests[i][0], tests[i][1], e, messages[e]);
    }
    return 0;
}
