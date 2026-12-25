# Day 035 · Storage Classes: auto, register, static and extern

_Functions_

## The four storage classes
A storage class sets **where** a variable is stored, its **scope**, **lifetime** and **default value**.

| Storage class | Where | Default value | Scope | Lifetime |
|---------------|-------|---------------|-------|----------|
| `auto` | stack | garbage | block | block |
| `register` | CPU register (a hint) | garbage | block | block |
| `static` (local) | data segment | 0 | block | whole program |
| `static` (global) | data segment | 0 | **this file only** | whole program |
| `extern` | data segment | 0 | all files | whole program |

## auto
Every local variable is `auto` by default; nobody writes the keyword. (In C23 `auto` gets a new meaning: type inference.)

## register
Asks the compiler to keep a variable in a CPU register. Modern compilers decide better themselves, so it is mostly historical. You **cannot take the address** (`&`) of a register variable.

## static
- On a **local** variable: keeps its value between calls (counters, caches).
- On a **global variable or function**: makes it **private to the file** (internal linkage). Other files cannot see it. Use this for helper functions that should not be part of a module's interface.

## extern
Declares a variable that is **defined in another file** (or later in the same file). It does not create the variable:
```c
// config.c
int baud_rate = 9600;            // definition (memory allocated here)
// main.c
extern int baud_rate;            // declaration: "it exists somewhere"
```
Usually the `extern` declaration goes in a header file.

## Examples

### Example 1: auto, register and static locals  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

double running_average(double x)
{
    static double sum = 0;          /* keeps values between calls */
    static int count = 0;
    sum += x;
    count++;
    return sum / count;
}

int main(void)
{
    auto int a = 5;                 /* 'auto' is the default; the keyword is never needed */
    register int i;                 /* only a hint; &i is not allowed */
    int total = 0;
    for (i = 1; i <= 100; i++)
        total += i;
    printf("a = %d, total = %d\n", a, total);

    double samples[] = {230.5, 229.0, 231.5, 228.0};
    for (int k = 0; k < 4; k++)
        printf("after sample %.1f, running average = %.2f\n", samples[k], running_average(samples[k]));
    return 0;
}
```

### Example 2: extern: sharing a variable between two files  ([`example_2.c`](example_2.c))

```c
// Compile: gcc example_2.c settings.c -o example_2
// Run: ./example_2
#include <stdio.h>

extern int sample_rate_hz;          /* defined in settings.c */
extern const char *device_name;
void print_settings(void);          /* defined in settings.c */

int main(void)
{
    print_settings();
    sample_rate_hz = 2000;          /* change the shared variable */
    printf("main changed the rate to %d Hz\n", sample_rate_hz);
    print_settings();
    return 0;
}
```

### The file with the definitions used by example 2  ([`settings.c`](settings.c))

```c
#include <stdio.h>

int sample_rate_hz = 1000;               /* definition: memory is allocated here */
const char *device_name = "Energy Meter EM-01";

static int print_count = 0;              /* static global: private to this file */

static void print_header(void)           /* static function: private to this file */
{
    printf("== settings (printed %d times) ==\n", ++print_count);
}

void print_settings(void)
{
    print_header();
    printf("device: %s, sample rate: %d Hz\n", device_name, sample_rate_hz);
}
```

### Example 3: static functions and variables hide details  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

/* A tiny "module": only get_next_token() is meant to be used from outside.
   In a multi-file program, 'static' keeps the helpers invisible to other files. */
static int token_counter = 0;

static int checksum(int value)
{
    return (value * 31 + 7) % 97;
}

int get_next_token(void)
{
    token_counter++;
    return token_counter * 100 + checksum(token_counter);
}

int main(void)
{
    for (int i = 0; i < 4; i++)
        printf("token %d: %d\n", i + 1, get_next_token());
    return 0;
}
```

## Practice

1. Write a function that returns a new roll number each time it is called, starting from 101.
2. Make a two-file program where `main.c` uses a global `int max_users` defined in `config.c`.
3. What happens if two files both define `int count = 0;` (without static) and you link them?
4. Try `register int r; int *p = &r;` and read the error.

---

[⬅ Day 034](../Day-034-Scope-and-Lifetime-of-Variables/README.md) · [🏠 Home](../README.md) · [Day 036 ➡](../Day-036-Recursion-Functions-that-Call-Themselves/README.md)
