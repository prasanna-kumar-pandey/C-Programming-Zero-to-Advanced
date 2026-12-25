# Day 087 · Date and Time: time.h

_Preprocessor and Advanced C_

## Types and functions
| Item | Meaning |
|------|---------|
| `time_t` | calendar time (usually seconds since 1 Jan 1970 UTC, the "Unix epoch") |
| `time(NULL)` | current time as `time_t` |
| `struct tm` | broken-down time: `tm_year` (years since **1900**), `tm_mon` (**0–11**), `tm_mday`, `tm_hour`, `tm_min`, `tm_sec`, `tm_wday` (0 = Sunday), `tm_yday` |
| `localtime(&t)`, `gmtime(&t)` | `time_t` → `struct tm` (local / UTC) |
| `mktime(&tm)` | `struct tm` → `time_t` (also normalizes: day 32 becomes the next month) |
| `strftime(buf, size, fmt, &tm)` | format: `%Y-%m-%d %H:%M:%S`, `%A` weekday, `%B` month name, `%j` day of year |
| `difftime(t2, t1)` | difference in seconds (double) |
| `clock()` | processor time used; divide by `CLOCKS_PER_SEC` to get seconds |

## Measuring performance
`clock()` measures CPU time of your program — good for comparing algorithms. For wall-clock time with better resolution use `timespec_get` (C11) or `clock_gettime` (POSIX).

## Note
`localtime` returns a pointer to a static buffer (not thread-safe); `localtime_r` (POSIX) / `localtime_s` (Windows/C11 Annex K) are safe versions.

## Examples

### Example 1: Current date and time, formatted  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <time.h>

int main(void)
{
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char buf[100];

    printf("seconds since 1970: %lld\n", (long long)now);
    printf("today: %02d/%02d/%d (day %d of the year)\n", t->tm_mday, t->tm_mon + 1, t->tm_year + 1900, t->tm_yday + 1);

    strftime(buf, sizeof buf, "%A, %d %B %Y, %H:%M:%S", t);
    printf("strftime: %s\n", buf);
    strftime(buf, sizeof buf, "%Y-%m-%d_%H%M%S", t);
    printf("timestamp for a file name: log_%s.txt\n", buf);
    return 0;
}
```

### Example 2: Date arithmetic: days between dates and adding days  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <time.h>

time_t make_date(int day, int month, int year)
{
    struct tm t = {0};
    t.tm_mday = day;
    t.tm_mon = month - 1;
    t.tm_year = year - 1900;
    t.tm_hour = 12;                 /* noon avoids daylight-saving surprises */
    return mktime(&t);
}

int main(void)
{
    time_t start = make_date(1, 8, 2023);       /* admission */
    time_t end = make_date(31, 5, 2027);        /* graduation */
    printf("days at college: %.0f\n", difftime(end, start) / 86400);

    struct tm due = {0};
    due.tm_mday = 26 + 45;                      /* 45 days after 26 Nov 2025: mktime normalizes it */
    due.tm_mon = 10;
    due.tm_year = 2025 - 1900;
    due.tm_hour = 12;
    mktime(&due);
    char buf[40];
    strftime(buf, sizeof buf, "%d %B %Y (%A)", &due);
    printf("bill due 45 days after 26 Nov 2025: %s\n", buf);

    const char *days[] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
    time_t d = make_date(15, 8, 1947);
    printf("15 August 1947 was a %s\n", days[localtime(&d)->tm_wday]);
    return 0;
}
```

### Example 3: Timing code with clock()  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <time.h>

long long fib_slow(int n) { return n < 2 ? n : fib_slow(n - 1) + fib_slow(n - 2); }

int main(void)
{
    clock_t t0 = clock();
    long long r = fib_slow(30);
    clock_t t1 = clock();
    printf("fib_slow(30) = %lld took %.3f s of CPU time\n", r, (double)(t1 - t0) / CLOCKS_PER_SEC);

    t0 = clock();
    volatile double x = 0;
    for (long i = 0; i < 20000000; i++) x += i * 0.5;
    t1 = clock();
    printf("20 million multiply-adds took %.3f s\n", (double)(t1 - t0) / CLOCKS_PER_SEC);

    struct timespec a, b;                       /* C11 wall-clock timer */
    timespec_get(&a, TIME_UTC);
    for (volatile int i = 0; i < 1000000; i++) { }
    timespec_get(&b, TIME_UTC);
    printf("empty loop of 1 million: %.3f ms\n", (b.tv_sec - a.tv_sec) * 1e3 + (b.tv_nsec - a.tv_nsec) / 1e6);
    return 0;
}
```

## Practice

1. Read a birth date and print the age in years, months and days.
2. Print the calendar of the current month.
3. Print the weekday of your birthday for the next 5 years.
4. Compare the time taken by bubble sort and qsort for 20,000 numbers.

---

[⬅ Day 086](../Day-086-The-Standard-Library-Toolbox-stdlib-h/README.md) · [🏠 Home](../README.md) · [Day 088 ➡](../Day-088-Advanced-Bit-Manipulation-for-Embedded-Systems/README.md)
