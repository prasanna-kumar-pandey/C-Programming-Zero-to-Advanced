# Day 059 · Pointers and Functions: Call by Reference

_Pointers_

## Simulating call by reference
C passes everything by value, but if the value is an **address**, the function can change what it points to:
```c
void increment(int *x) { (*x)++; }
increment(&count);
```
Typical uses: swap, returning several results, changing an array, updating a struct, scanf (`scanf("%d", &n)` gets the address).

## Returning a pointer from a function
Safe to return:
- a pointer **into an array the caller passed** (e.g. the position of the max),
- a pointer to a **static** or **global** variable,
- a pointer to **malloc'ed** memory (the caller must free it),
- a string literal.

**Never** return a pointer to a **local (automatic) variable**: it is destroyed when the function returns (dangling pointer). GCC warns: "function returns address of local variable".

## const in parameters
- `const int *p` — the function promises **not to change** the data through p (use it for read-only inputs).
- This documents the intent and lets the compiler catch mistakes.

## Examples

### Example 1: Changing caller variables: swap, increment, normalize  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

void swap(int *a, int *b)            { int t = *a; *a = *b; *b = t; }
void increment(int *counter)         { (*counter)++; }
void clamp(double *v, double lo, double hi)
{
    if (*v < lo) *v = lo;
    if (*v > hi) *v = hi;
}

int main(void)
{
    int x = 3, y = 8;
    swap(&x, &y);
    printf("x = %d, y = %d\n", x, y);

    int visits = 0;
    for (int i = 0; i < 5; i++) increment(&visits);
    printf("visits = %d\n", visits);

    double duty = 1.25;              /* a PWM duty cycle must stay between 0 and 1 */
    clamp(&duty, 0.0, 1.0);
    printf("duty = %.2f\n", duty);
    return 0;
}
```

### Example 2: Returning pointers: valid and invalid cases  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int *largest(int *a, int n)          /* OK: points into the caller's array */
{
    int *best = a;
    for (int i = 1; i < n; i++)
        if (a[i] > *best) best = &a[i];
    return best;
}

const char *status_text(int code)    /* OK: string literals live for the whole program */
{
    return code == 0 ? "OK" : code == 1 ? "WARNING" : "FAULT";
}

int *counter(void)                   /* OK: static variable survives the call */
{
    static int count = 0;
    count++;
    return &count;
}

/* NOT OK (do not do this):
int *bad(void) { int local = 5; return &local; }   // local is gone after the return
*/

int main(void)
{
    int temps[] = {31, 38, 35, 41, 29};
    int *hot = largest(temps, 5);
    *hot = 40;                                     /* we may even change it through the pointer */
    printf("hottest reading was corrected to %d\n", temps[3]);

    for (int c = 0; c < 3; c++)
        printf("status %d = %s\n", c, status_text(c));

    counter(); counter();
    printf("counter called %d times\n", *counter());
    return 0;
}
```

### Example 3: Statistics of an array returned through pointers  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <math.h>

void stats(const double *x, int n, double *mean, double *sd, double *min, double *max)
{
    double s = 0, s2 = 0;
    *min = *max = x[0];
    for (int i = 0; i < n; i++) {
        s += x[i];
        s2 += x[i] * x[i];
        if (x[i] < *min) *min = x[i];
        if (x[i] > *max) *max = x[i];
    }
    *mean = s / n;
    *sd = sqrt(s2 / n - (*mean) * (*mean));
}

int main(void)
{
    double volts[] = {229.5, 231.0, 230.2, 228.7, 232.1, 230.0};
    double mean, sd, lo, hi;
    stats(volts, 6, &mean, &sd, &lo, &hi);
    printf("mean %.2f V, standard deviation %.3f V, range %.1f to %.1f V\n", mean, sd, lo, hi);
    return 0;
}
```

## Practice

1. Write `void split_time(int seconds, int *h, int *m, int *s)`.
2. Write `void quadratic(double a, double b, double c, double *r1, double *r2, int *n_roots)`.
3. Write `char *find_char(char *s, char c)` that returns a pointer to the first c or NULL.
4. Compile the commented `bad()` function with `-Wall` and read the warning.

---

[⬅ Day 058](../Day-058-Pointers-and-Arrays/README.md) · [🏠 Home](../README.md) · [Day 060 ➡](../Day-060-Pointers-and-Strings/README.md)
