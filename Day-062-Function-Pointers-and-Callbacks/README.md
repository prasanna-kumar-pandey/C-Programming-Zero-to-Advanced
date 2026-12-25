# Day 062 · Function Pointers and Callbacks

_Pointers_

## Functions have addresses too
```c
int add(int a, int b) { return a + b; }
int (*op)(int, int) = add;     // op: pointer to a function taking (int, int) and returning int
int r = op(3, 4);              // call through the pointer (same as (*op)(3, 4))
```

## typedef makes them readable
```c
typedef int (*BinaryOp)(int, int);
BinaryOp ops[] = {add, sub, mul};
```

## Uses
- **Callbacks**: pass behaviour to a function — `qsort`'s comparator, event handlers, "apply this function to every element".
- **Dispatch tables**: an array of functions indexed by a menu choice or a command code (replaces long switch statements; used in interpreters and state machines).
- **Plug-in behaviour** in embedded systems: interrupt vector tables are arrays of function pointers.

## Examples

### Example 1: Pointers to functions and a dispatch table  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

double add(double a, double b) { return a + b; }
double sub(double a, double b) { return a - b; }
double mul(double a, double b) { return a * b; }
double divi(double a, double b) { return b != 0 ? a / b : 0; }

typedef double (*Operation)(double, double);

int main(void)
{
    Operation op = add;
    printf("op(2, 3) = %.1f\n", op(2, 3));
    op = mul;
    printf("op(2, 3) = %.1f\n", op(2, 3));

    Operation table[] = {add, sub, mul, divi};     /* dispatch table */
    const char *symbols = "+-*/";
    for (int i = 0; i < 4; i++)
        printf("12 %c 4 = %.2f\n", symbols[i], table[i](12, 4));
    return 0;
}
```

### Example 2: Callbacks: apply, filter and qsort comparators  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void apply(double *x, int n, double (*f)(double))
{
    for (int i = 0; i < n; i++) x[i] = f(x[i]);
}

int count_if(const int *a, int n, int (*pred)(int))
{
    int c = 0;
    for (int i = 0; i < n; i++) if (pred(a[i])) c++;
    return c;
}

double to_kw(double w) { return w / 1000; }
int is_even(int v)     { return v % 2 == 0; }
int is_big(int v)      { return v > 50; }

int by_length(const void *a, const void *b)
{
    const char *x = *(const char *const *)a, *y = *(const char *const *)b;
    return (int)strlen(x) - (int)strlen(y);
}

int main(void)
{
    double power[] = {1500, 750, 2200};
    apply(power, 3, to_kw);
    printf("in kW: %.2f %.2f %.2f\n", power[0], power[1], power[2]);

    int nums[] = {12, 75, 33, 58, 90, 7};
    printf("even: %d, bigger than 50: %d\n", count_if(nums, 6, is_even), count_if(nums, 6, is_big));

    const char *words[] = {"transformer", "fuse", "relay", "busbar", "CT"};
    qsort(words, 5, sizeof words[0], by_length);
    printf("by length:");
    for (int i = 0; i < 5; i++) printf(" %s", words[i]);
    printf("\n");
    return 0;
}
```

### Example 3: Numerical methods with a function as a parameter  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <math.h>

/* Trapezoidal rule: integral of f from a to b with n strips */
double integrate(double (*f)(double), double a, double b, int n)
{
    double h = (b - a) / n, s = (f(a) + f(b)) / 2;
    for (int i = 1; i < n; i++)
        s += f(a + i * h);
    return s * h;
}

/* Newton-Raphson needs the function and its derivative */
double newton(double (*f)(double), double (*df)(double), double x)
{
    for (int i = 0; i < 20; i++)
        x -= f(x) / df(x);
    return x;
}

double square(double x)    { return x * x; }
double f(double x)         { return x * x * x - 2 * x - 5; }
double df(double x)        { return 3 * x * x - 2; }
double v_squared(double t) { double v = 325.27 * sin(100 * acos(-1.0) * t); return v * v; }

int main(void)
{
    printf("integral of x^2 from 0 to 3 = %.6f (exact 9)\n", integrate(square, 0, 3, 1000));
    printf("integral of sin from 0 to pi = %.6f (exact 2)\n", integrate(sin, 0, acos(-1.0), 1000));
    printf("root of x^3 - 2x - 5 = %.10f\n", newton(f, df, 2));

    double T = 0.02;                    /* one cycle of 50 Hz */
    double rms = sqrt(integrate(v_squared, 0, T, 2000) / T);
    printf("RMS of a 325.27 V peak sine wave = %.2f V\n", rms);
    return 0;
}
```

## Practice

1. Write `void for_each(int *a, int n, void (*action)(int))` and use it to print and to sum.
2. Make a menu-driven calculator using an array of function pointers instead of a switch.
3. Sort an array of structs (or parallel arrays) with qsort and two different comparators.
4. Integrate e^(−x²) from 0 to 1 with Simpson's rule passed as a function pointer.

---

[⬅ Day 061](../Day-061-Pointers-to-Pointers-Arrays-of-Pointers-and-Pointers-to-Arrays/README.md) · [🏠 Home](../README.md) · [Day 063 ➡](../Day-063-void-Pointers-const-Pointers-and-Common-Pointer-Bugs/README.md)
