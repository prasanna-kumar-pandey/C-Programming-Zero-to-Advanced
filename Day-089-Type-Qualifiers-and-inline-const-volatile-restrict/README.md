# Day 089 · Type Qualifiers and inline: const, volatile, restrict

_Preprocessor and Advanced C_

## const
- `const int x = 5;` read-only variable.
- `const` parameters document "this function does not change it" (especially `const T *`).
- Global `const` tables can be placed in **flash/ROM** by embedded compilers, saving RAM.
- `const` is not a true compile-time constant in C (it cannot be a case label); use `enum` or `#define` for that.

## volatile
Tells the compiler: **this value can change outside the program's control**, so read it from memory every time and never optimise accesses away.
Used for:
- memory-mapped **hardware registers** (`*(volatile uint32_t *)0x40020014`),
- variables changed in an **interrupt service routine** or a **signal handler**,
- variables in shared memory.
`volatile` does **not** make code thread-safe (use atomics or mutexes).

## restrict (C99)
`void add(int *restrict a, const int *restrict b, int n)` — a promise that the pointers do not overlap. The compiler can optimise more (vectorize). Breaking the promise is undefined behaviour. `memcpy` uses restrict; `memmove` does not.

## inline functions
`static inline int square(int x) { return x * x; }` — suggests replacing the call by the body (no call overhead). Put small helpers as `static inline` in headers. The compiler decides in the end (with `-O2` it inlines on its own).

## Examples

### Example 1: const in practice: lookup tables and read-only parameters  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

/* A constant table: on a microcontroller it can stay in flash memory */
static const unsigned char sine_table[16] = {
    128, 177, 218, 245, 255, 245, 218, 177, 128, 79, 38, 11, 0, 11, 38, 79
};

static const char *const phase_names[3] = {"R", "Y", "B"};   /* const pointers to const text */

double peak(const double *samples, int n)       /* promises not to change the samples */
{
    double p = samples[0];
    for (int i = 1; i < n; i++)
        if (samples[i] > p) p = samples[i];
    return p;
}

int main(void)
{
    printf("8-bit sine table for a DAC:");
    for (int i = 0; i < 16; i++) printf(" %d", sine_table[i]);
    printf("\n");

    double v[3][4] = {{230, 325, 0, -325}, {231, 320, 5, -321}, {229, 330, -2, -329}};
    for (int ph = 0; ph < 3; ph++)
        printf("phase %s peak = %.0f V\n", phase_names[ph], peak(v[ph], 4));
    return 0;
}
```

### Example 2: volatile: a flag changed by a signal handler  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <signal.h>

/* The handler may run at any moment, so main must re-read the flag every time:
   volatile sig_atomic_t is the type the C standard guarantees for this. */
static volatile sig_atomic_t alarm_count = 0;

void handler(int sig)
{
    (void)sig;
    alarm_count++;
}

int main(void)
{
    signal(SIGINT, handler);        /* SIGINT is what Ctrl+C sends */
    for (int i = 0; i < 3; i++) {
        raise(SIGINT);              /* send the signal to ourselves */
        signal(SIGINT, handler);    /* some systems reset the handler after each signal */
    }
    printf("the signal handler ran %d times\n", (int)alarm_count);

    /* Typical embedded use (not runnable on a PC):
       #define GPIOA_IDR (*(volatile uint32_t *)0x40020010u)
       while ((GPIOA_IDR & (1u << 0)) == 0) { }   // wait for a button: must re-read the register each time */
    return 0;
}
```

### Example 3: restrict and inline  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

static inline double clampd(double x, double lo, double hi)
{
    return x < lo ? lo : x > hi ? hi : x;
}

/* restrict: out, a and b never overlap, so the compiler may vectorize the loop */
void add_vectors(double *restrict out, const double *restrict a, const double *restrict b, int n)
{
    for (int i = 0; i < n; i++)
        out[i] = a[i] + b[i];
}

int main(void)
{
    double a[5] = {1, 2, 3, 4, 5}, b[5] = {10, 20, 30, 40, 50}, c[5];
    add_vectors(c, a, b, 5);
    for (int i = 0; i < 5; i++) printf("%.0f ", c[i]);
    printf("\n");

    double duty[] = {-0.2, 0.45, 1.3};
    for (int i = 0; i < 3; i++) printf("clamp(%.2f) = %.2f\n", duty[i], clampd(duty[i], 0, 1));
    return 0;
}
```

## Practice

1. Make a `const` table of the days in each month and use it in a function.
2. Explain why a loop `while (!flag);` may never end without `volatile` when the flag is changed by an interrupt.
3. Write `static inline` functions `min_i`, `max_i` and `abs_i` in a header.
4. What happens if you call `add_vectors(a, a, b, 5)` (overlapping) with restrict?

---

[⬅ Day 088](../Day-088-Advanced-Bit-Manipulation-for-Embedded-Systems/README.md) · [🏠 Home](../README.md) · [Day 090 ➡](../Day-090-Modern-C-C99-C11-and-C23-Features/README.md)
