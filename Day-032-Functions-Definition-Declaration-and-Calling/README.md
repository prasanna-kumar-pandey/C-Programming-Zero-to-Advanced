# Day 032 · Functions: Definition, Declaration and Calling

_Functions_

## Why functions?
A **function** is a named block of code that does one job. Functions let you:
- **reuse** code instead of copying it,
- **divide** a big problem into small, testable pieces,
- give a **name** to an idea (`is_prime(n)` reads better than 6 lines of loop),
- find and fix bugs in one place.

## Parts of a function
```c
int add(int a, int b);          // 1. declaration (prototype): name, return type, parameter types

int main(void) {
    int s = add(3, 4);          // 2. call: arguments 3 and 4 are copied into a and b
}

int add(int a, int b) {         // 3. definition: the body
    return a + b;               //    return sends a value back to the caller
}
```

## Rules
- A function must be **declared before it is called**. Either define it above `main`, or put a prototype above `main` and the definition below.
- The **return type** can be any type, or `void` (returns nothing).
- `return;` (no value) leaves a void function early; `return value;` leaves and returns a value.
- Parameter list `(void)` means "no parameters". In C, empty `()` means "unspecified parameters" (old style): write `(void)`.
- C has **no function overloading**: two functions cannot have the same name.
- A function cannot be defined inside another function.

## Kinds of functions
| Kind | Examples |
|------|----------|
| **Library** functions | `printf`, `sqrt`, `strlen` (declared in headers) |
| **User-defined** functions | the ones you write |

By arguments and return value: no args/no return (`void greet(void)`), args/no return (`void print_line(int n)`), no args/return (`int read_number(void)`), args/return (`int max(int a, int b)`).

## Examples

### Example 1: The four kinds of functions  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

void print_line(void);                 /* no arguments, no return value  */
void print_stars(int n);               /* argument, no return value      */
int  get_default_marks(void);          /* no arguments, returns a value   */
int  max(int a, int b);                /* arguments and a return value    */

int main(void)
{
    print_line();
    print_stars(10);
    printf("Default marks: %d\n", get_default_marks());
    printf("max(17, 42) = %d\n", max(17, 42));
    printf("max of three = %d\n", max(max(5, 19), 12));   /* a call inside a call */
    print_line();
    return 0;
}

void print_line(void)
{
    printf("------------------------------\n");
}

void print_stars(int n)
{
    for (int i = 0; i < n; i++)
        putchar('*');
    putchar('\n');
}

int get_default_marks(void)
{
    return 40;
}

int max(int a, int b)
{
    return a > b ? a : b;
}
```

### Example 2: Functions that return early and return bool  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <stdbool.h>

bool is_prime(int n)
{
    if (n < 2)
        return false;              /* early return */
    for (int d = 2; d * d <= n; d++)
        if (n % d == 0)
            return false;
    return true;
}

char grade(double percent)
{
    if (percent >= 90) return 'O';
    if (percent >= 75) return 'A';
    if (percent >= 60) return 'B';
    if (percent >= 40) return 'C';
    return 'F';
}

int main(void)
{
    for (int n = 1; n <= 20; n++)
        if (is_prime(n))
            printf("%d ", n);
    printf("are the primes up to 20\n");

    double p[] = {95.5, 81, 64, 39.9};
    for (int i = 0; i < 4; i++)
        printf("%.1f%% -> grade %c\n", p[i], grade(p[i]));
    return 0;
}
```

### Example 3: Reusable engineering functions  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <math.h>

double power_dc(double volts, double amps)       { return volts * amps; }
double resistance_series(double r1, double r2)   { return r1 + r2; }
double resistance_parallel(double r1, double r2) { return r1 * r2 / (r1 + r2); }

double three_phase_power(double line_volts, double line_amps, double pf)
{
    return sqrt(3.0) * line_volts * line_amps * pf;
}

double celsius_to_fahrenheit(double c) { return c * 9.0 / 5.0 + 32; }

int main(void)
{
    printf("DC power 12 V x 2.5 A       = %.2f W\n", power_dc(12, 2.5));
    printf("100 + 220 ohm in series     = %.2f ohm\n", resistance_series(100, 220));
    printf("100 || 220 ohm in parallel  = %.2f ohm\n", resistance_parallel(100, 220));
    printf("3-phase 415 V, 20 A, pf 0.85 = %.2f kW\n", three_phase_power(415, 20, 0.85) / 1000);
    printf("Transformer oil at 85 C     = %.1f F\n", celsius_to_fahrenheit(85));
    return 0;
}
```

## Practice

1. Write `int cube(int x)` and print the cubes of 1 to 10.
2. Write `int is_leap(int year)` and use it to count leap years between 1900 and 2100.
3. Write `double area_circle(double r)`, `double area_rect(double l, double w)` and a menu that uses them.
4. Call a function before declaring it and compile with `-Wall`. What does the compiler say?

---

[⬅ Day 031](../Day-031-Practice-Day-Menu-Driven-Programs-and-Games-with-Loops/README.md) · [🏠 Home](../README.md) · [Day 033 ➡](../Day-033-Parameters-Arguments-and-Call-by-Value/README.md)
