# Day 055 · Converting Between Strings and Numbers: sprintf, sscanf, atoi and strtol

_Strings_

## String → number
| Function | Notes |
|----------|-------|
| `atoi(s)`, `atol`, `atof` | simple, but **no error detection**: `atoi("abc")` is 0, same as `atoi("0")` |
| `strtol(s, &end, base)`, `strtoul`, `strtoll` | reports where parsing stopped and sets `errno = ERANGE` on overflow; any base 2–36 |
| `strtod(s, &end)` | for doubles |
| `sscanf(s, "%d %lf", &a, &b)` | parse several values; returns how many were read |

## Number → string
| Function | Notes |
|----------|-------|
| `sprintf(buf, fmt, ...)` | like printf into a buffer — **no size check** |
| `snprintf(buf, size, fmt, ...)` | **safe**: use this |

## Validating input with strtol
```c
char *end;
errno = 0;
long v = strtol(text, &end, 10);
if (end == text)          → no digits at all
else if (*end != '\0')    → extra characters after the number
else if (errno == ERANGE) → too big
```
`itoa` is not standard C: use `snprintf`.

## Examples

### Example 1: atoi vs. strtol: detecting bad input  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

int parse_int(const char *text, long *out)
{
    char *end;
    errno = 0;
    long v = strtol(text, &end, 10);
    if (end == text) return 0;                  /* no number */
    if (*end != '\0') return 0;                 /* junk after the number */
    if (errno == ERANGE) return 0;              /* out of range */
    *out = v;
    return 1;
}

int main(void)
{
    const char *inputs[] = {"230", "-15", "12abc", "abc", "", "99999999999999999999"};
    for (int i = 0; i < 6; i++) {
        long v;
        printf("%-22s atoi = %-11d ", inputs[i], atoi(inputs[i]));
        if (parse_int(inputs[i], &v)) printf("strtol: valid %ld\n", v);
        else                          printf("strtol: INVALID\n");
    }

    printf("strtol(\"ff\", 16) = %ld, strtol(\"1011\", 2) = %ld, strtol(\"777\", 8) = %ld\n",
           strtol("ff", NULL, 16), strtol("1011", NULL, 2), strtol("777", NULL, 8));
    printf("strtod(\"3.3e3 V\") = %.1f\n", strtod("3.3e3 V", NULL));
    return 0;
}
```

### Example 2: sscanf: parsing structured text  ([`example_2.c`](example_2.c))

```c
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
```

### Example 3: snprintf: numbers to strings, padding and building file names  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <string.h>

int main(void)
{
    char buf[40];

    snprintf(buf, sizeof buf, "%d", 2025);
    printf("int to string: \"%s\" (length %zu)\n", buf, strlen(buf));

    snprintf(buf, sizeof buf, "%.3f", 3.14159265);
    printf("double to string: \"%s\"\n", buf);

    for (int day = 1; day <= 3; day++) {
        char filename[32];
        snprintf(filename, sizeof filename, "readings_%04d_%02d.csv", 2025, day);
        printf("file: %s\n", filename);
    }

    /* reverse a number by converting it to text */
    long n = 987654321;
    snprintf(buf, sizeof buf, "%ld", n);
    int len = (int)strlen(buf);
    for (int i = 0; i < len / 2; i++) { char t = buf[i]; buf[i] = buf[len - 1 - i]; buf[len - 1 - i] = t; }
    printf("%ld reversed as text: %s\n", n, buf);
    return 0;
}
```

## Practice

1. Read a line with fgets and print the sum of all valid integers in it (use `strtol` in a loop with the `end` pointer).
2. Parse "12:45:30" into hours, minutes, seconds and print the total seconds.
3. Convert a number to a string with thousands separators (1234567 → "1,234,567").
4. Write a program that asks for an age until a valid integer between 1 and 120 is typed.

---

[⬅ Day 054](../Day-054-Arrays-of-Strings/README.md) · [🏠 Home](../README.md) · [Day 056 ➡](../Day-056-Pointers-Addresses-and/README.md)
