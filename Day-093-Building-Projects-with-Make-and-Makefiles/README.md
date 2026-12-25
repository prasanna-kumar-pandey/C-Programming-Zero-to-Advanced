# Day 093 · Building Projects with Make and Makefiles

_Preprocessor and Advanced C_

## Why make?
A project with many `.c` files needs many gcc commands, and after a change only the affected files should be recompiled. **make** reads a **Makefile** that describes targets, their dependencies and the commands to build them, and rebuilds only what changed (by comparing file times).

## Rule syntax
```make
target: dependencies
<TAB>command
```
The command line **must start with a TAB**, not spaces.

## Variables and automatic variables
```make
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -g
$@   the target          $<   the first dependency          $^   all dependencies
%.o: %.c                 pattern rule: how to make any .o from its .c
```

## Common targets
`all` (default, the first rule), `clean` (delete generated files), `run`, `test`. Mark them `.PHONY` because they are not files.

## Usage
```
make            # build the first target
make clean      # run the clean rule
make -j4        # build in parallel
make CFLAGS=-O2 # override a variable
```
Bigger projects use **CMake** (generates Makefiles or Visual Studio projects) or **Meson**.

## Examples

### The program: a small sensor statistics app  ([`main.c`](main.c))

```c
// Compile: gcc main.c stats.c sensor.c -o sensor_app -lm
// Run: ./sensor_app
// Or simply run: make      (uses the Makefile in this folder)
#include <stdio.h>
#include "stats.h"
#include "sensor.h"

int main(void)
{
    double samples[24];
    int n = sensor_read_day(samples, 24);
    printf("readings: %d\n", n);
    printf("mean %.2f, min %.2f, max %.2f, std dev %.3f\n",
           stats_mean(samples, n), stats_min(samples, n), stats_max(samples, n), stats_stddev(samples, n));
    return 0;
}
```

### Statistics module header  ([`stats.h`](stats.h))

```c
#ifndef STATS_H
#define STATS_H
double stats_mean(const double *x, int n);
double stats_min(const double *x, int n);
double stats_max(const double *x, int n);
double stats_stddev(const double *x, int n);
#endif
```

### Statistics module  ([`stats.c`](stats.c))

```c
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
```

### Sensor module header  ([`sensor.h`](sensor.h))

```c
#ifndef SENSOR_H
#define SENSOR_H
int sensor_read_day(double *out, int max);   /* fills hourly temperatures, returns the count */
#endif
```

### Sensor module (simulated data)  ([`sensor.c`](sensor.c))

```c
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
```

### The Makefile  ([`Makefile`](Makefile))

```makefile
# Build with: make        Run with: make run        Clean with: make clean
CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -g
LDLIBS  = -lm
TARGET  = sensor_app
OBJS    = main.o stats.o sensor.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@ $(LDLIBS)

# pattern rule: any .o is built from the .c with the same name
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# header dependencies: rebuild when a header changes
main.o: stats.h sensor.h
stats.o: stats.h
sensor.o: sensor.h

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all run clean
```

## Practice

1. Run `make`, then `touch stats.c` and run `make` again. Which files are recompiled?
2. Add a `release` target that builds with `-O2 -DNDEBUG`.
3. Add a new module `report.c` / `report.h` and update the Makefile.
4. Replace the header dependency lines with automatic dependencies using `-MMD -MP` and `-include $(OBJS:.o=.d)`.

---

[⬅ Day 092](../Day-092-Error-Handling-Patterns-errno-assert-Return-Codes-and-setjmp/README.md) · [🏠 Home](../README.md) · [Day 094 ➡](../Day-094-Debugging-with-gdb-and-Printf-Debugging/README.md)
