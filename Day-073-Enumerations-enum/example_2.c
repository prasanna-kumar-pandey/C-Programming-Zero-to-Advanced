/* Day 073 · Enumerations: enum
 * A traffic light state machine
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

typedef enum { RED, RED_AMBER, GREEN, AMBER } LightState;

const char *state_text[] = {"RED", "RED+AMBER", "GREEN", "AMBER"};
const int duration_s[] = {30, 3, 25, 4};

LightState next_state(LightState s)
{
    switch (s) {
    case RED:       return RED_AMBER;
    case RED_AMBER: return GREEN;
    case GREEN:     return AMBER;
    case AMBER:     return RED;
    }
    return RED;
}

int main(void)
{
    LightState s = RED;
    int clock = 0;
    for (int step = 0; step < 6; step++) {
        printf("t = %3d s: %-10s for %2d s\n", clock, state_text[s], duration_s[s]);
        clock += duration_s[s];
        s = next_state(s);
    }
    return 0;
}
