# Day 073 · Enumerations: enum

_Structures, Unions and Enums_

## Named integer constants
```c
enum Color { RED, GREEN, BLUE };           // RED = 0, GREEN = 1, BLUE = 2
enum Level { LOW = 1, MEDIUM = 5, HIGH };  // HIGH = 6 (previous + 1)
enum Color c = GREEN;
```
- An enum is an **int** underneath: you can compare, switch on it and use it as an array index.
- Makes code readable: `if (state == STATE_FAULT)` instead of `if (state == 3)`.
- Enumerators are constants: they can be array sizes and case labels.
- A common trick: add a last member `COUNT` to get the number of values.

## enum vs. #define
| enum | #define |
|------|---------|
| grouped, a real type, visible to the debugger | plain text |
| values assigned automatically | each written by hand |
| follow scope rules | global |

## Typical uses
States of a **state machine** (traffic light, motor controller, vending machine), menu choices, error codes, days and months, modes.

C does not stop you from assigning any int to an enum variable, and enum names are global (prefix them: `LED_RED`, `MOTOR_STOPPED`).

## Examples

### Example 1: Enum basics: values, switch and arrays  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

enum Day { MON, TUE, WED, THU, FRI, SAT, SUN, DAY_COUNT };
enum HttpLike { OK = 200, NOT_FOUND = 404, SERVER_ERROR = 500 };

const char *day_name[DAY_COUNT] = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};

int main(void)
{
    for (enum Day d = MON; d < DAY_COUNT; d++) {
        printf("%s = %d: ", day_name[d], d);
        switch (d) {
        case SAT:
        case SUN: printf("weekend\n"); break;
        default:  printf("working day\n");
        }
    }
    enum HttpLike codes[] = {OK, NOT_FOUND, SERVER_ERROR};
    for (int i = 0; i < 3; i++) printf("code %d\n", codes[i]);
    printf("sizeof(enum Day) = %zu\n", sizeof(enum Day));
    return 0;
}
```

### Example 2: A traffic light state machine  ([`example_2.c`](example_2.c))

```c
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
```

### Example 3: Error codes with enum and a message table  ([`example_3.c`](example_3.c))

```c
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
```

## Practice

1. Create `enum Month` and print the number of days of each month using an array indexed by the enum.
2. Write a vending-machine state machine (IDLE, COIN_INSERTED, DISPENSING).
3. Create an enum for the menu of a calculator and use it in a switch.
4. What value does `C` get in `enum {A = 3, B, C = 10, D};`? And D?

---

[⬅ Day 072](../Day-072-Unions/README.md) · [🏠 Home](../README.md) · [Day 074 ➡](../Day-074-Bit-Fields-Padding-and-Alignment/README.md)
