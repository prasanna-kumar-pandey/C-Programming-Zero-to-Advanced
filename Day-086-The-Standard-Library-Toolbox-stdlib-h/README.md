# Day 086 · The Standard Library Toolbox: stdlib.h

_Preprocessor and Advanced C_

## Most useful functions of stdlib.h
| Area | Functions |
|------|-----------|
| Memory | `malloc`, `calloc`, `realloc`, `free` |
| Conversion | `atoi`, `atol`, `atof`, `strtol`, `strtoul`, `strtoll`, `strtod` |
| Random numbers | `rand`, `srand`, `RAND_MAX` |
| Searching/sorting | `qsort`, `bsearch` |
| Math on integers | `abs`, `labs`, `llabs`, `div`, `ldiv` |
| Program control | `exit`, `EXIT_SUCCESS`, `EXIT_FAILURE`, `atexit`, `abort`, `_Exit`, `quick_exit` |
| Environment | `getenv`, `system` |

## Random numbers
- `rand()` returns 0…RAND_MAX (at least 32767). Seed once with `srand(time(NULL))`.
- Integer in [lo, hi]: `lo + rand() % (hi - lo + 1)` (slightly biased; fine for games).
- Real in [0, 1): `rand() / (RAND_MAX + 1.0)`.
- `rand()` is not good enough for cryptography or serious simulations (use a better generator like xorshift or PCG).

## exit and atexit
`exit(code)` ends the program from anywhere: it flushes and closes open files and calls functions registered with `atexit` (cleanup, saving logs). `abort()` ends abnormally (no cleanup).

## system and getenv
`system("ls")` runs a shell command (non-portable, avoid with user input: security risk). `getenv("HOME")` reads an environment variable (NULL if missing).

## Examples

### Example 1: Random numbers: dice, ranges, shuffling and Monte Carlo pi  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <stdlib.h>

int rand_between(int lo, int hi) { return lo + rand() % (hi - lo + 1); }
double rand01(void)              { return rand() / (RAND_MAX + 1.0); }

int main(void)
{
    srand(42);                                  /* fixed seed: repeatable; use srand(time(NULL)) for real use */

    int count[7] = {0};
    for (int i = 0; i < 60000; i++) count[rand_between(1, 6)]++;
    printf("60000 dice rolls:");
    for (int f = 1; f <= 6; f++) printf(" %d:%d", f, count[f]);
    printf("\n");

    int deck[10];
    for (int i = 0; i < 10; i++) deck[i] = i + 1;
    for (int i = 9; i > 0; i--) {               /* Fisher-Yates shuffle */
        int j = rand() % (i + 1);
        int t = deck[i]; deck[i] = deck[j]; deck[j] = t;
    }
    printf("shuffled:");
    for (int i = 0; i < 10; i++) printf(" %d", deck[i]);

    int inside = 0, n = 1000000;
    for (int i = 0; i < n; i++) {
        double x = rand01(), y = rand01();
        if (x * x + y * y < 1) inside++;
    }
    printf("\nMonte Carlo estimate of pi with %d points: %.4f\n", n, 4.0 * inside / n);
    return 0;
}
```

### Example 2: abs, div, getenv and atexit  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <stdlib.h>

void goodbye(void)  { printf("atexit handler: saving logs... done\n"); }
void goodbye2(void) { printf("atexit handler 2 runs first (handlers run in reverse order)\n"); }

int main(void)
{
    atexit(goodbye);
    atexit(goodbye2);

    printf("abs(-17) = %d, llabs(-9000000000) = %lld\n", abs(-17), llabs(-9000000000LL));

    div_t d = div(47, 5);
    printf("47 / 5 -> quotient %d, remainder %d\n", d.quot, d.rem);

    const char *home = getenv("HOME");
    const char *missing = getenv("SURELY_NOT_SET_VARIABLE");
    printf("HOME is %s\n", home ? "set" : "not set");
    printf("SURELY_NOT_SET_VARIABLE is %s\n", missing ? missing : "(NULL)");

    printf("calling exit(EXIT_SUCCESS)...\n");
    exit(EXIT_SUCCESS);                     /* runs the atexit handlers */
}
```

### Example 3: bsearch on a sorted table of structs  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { const char *symbol; const char *name; double value; } Constant;

int by_symbol(const void *a, const void *b)
{
    return strcmp(((const Constant *)a)->symbol, ((const Constant *)b)->symbol);
}

int main(void)
{
    Constant table[] = {
        {"c", "speed of light (m/s)", 2.99792458e8},
        {"e", "elementary charge (C)", 1.602176634e-19},
        {"eps0", "vacuum permittivity (F/m)", 8.8541878128e-12},
        {"h", "Planck constant (J s)", 6.62607015e-34},
        {"k", "Boltzmann constant (J/K)", 1.380649e-23},
        {"mu0", "vacuum permeability (H/m)", 1.25663706212e-6},
    };
    size_t n = sizeof table / sizeof table[0];
    qsort(table, n, sizeof table[0], by_symbol);       /* bsearch needs sorted data */

    const char *wanted[] = {"h", "mu0", "g"};
    for (int i = 0; i < 3; i++) {
        Constant key = {wanted[i], NULL, 0};
        const Constant *c = bsearch(&key, table, n, sizeof table[0], by_symbol);
        if (c) printf("%-5s %-28s %.6e\n", c->symbol, c->name, c->value);
        else   printf("%-5s not in the table\n", wanted[i]);
    }
    return 0;
}
```

## Practice

1. Simulate 1000 coin tosses and print the longest run of heads.
2. Generate a random 8-character password with letters and digits.
3. Register two `atexit` functions and end the program with `exit(3)`. Check the exit code.
4. Use `qsort` and `bsearch` to look up a student's marks by roll number.

---

[⬅ Day 085](../Day-085-Variadic-Functions-stdarg-h/README.md) · [🏠 Home](../README.md) · [Day 087 ➡](../Day-087-Date-and-Time-time-h/README.md)
