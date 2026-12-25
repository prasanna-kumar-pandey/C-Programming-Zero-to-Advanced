# Day 033 · Parameters, Arguments and Call by Value

_Functions_

## Parameters vs. arguments
- **Parameters** (formal parameters) are the variables in the function definition: `int max(int a, int b)`.
- **Arguments** (actual parameters) are the values passed in the call: `max(x, 10)`.

## Call by value
C passes arguments **by value**: the function receives a **copy**. Changing the parameter inside the function does **not** change the caller's variable.
```c
void try_change(int x) { x = 100; }    // changes only the copy
int n = 5; try_change(n);              // n is still 5
```
To let a function change the caller's variable, pass its **address** (a pointer): `void change(int *p) { *p = 100; }` and call `change(&n)`. This is often called "call by reference" in C (Pointers phase).

## Arrays are different
When you pass an array, C passes the **address of its first element**, so the function can change the elements (Arrays phase).

## Returning more than one value
A function returns only one value. To get more: use pointer parameters (output parameters), return a `struct`, or use an array.

## Order of evaluation of arguments
In `f(a(), b())` the compiler may call `b()` first. Don't write code that depends on the order.

## Examples

### Example 1: Call by value: the original does not change  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

void try_to_double(int x)
{
    x = x * 2;
    printf("  inside the function: x = %d\n", x);
}

void really_double(int *p)          /* receives the ADDRESS */
{
    *p = *p * 2;
}

int main(void)
{
    int n = 21;
    printf("before: n = %d\n", n);
    try_to_double(n);
    printf("after try_to_double: n = %d (unchanged, the function got a copy)\n", n);

    really_double(&n);
    printf("after really_double(&n): n = %d\n", n);
    return 0;
}
```

### Example 2: Swap: why it needs pointers  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

void swap_wrong(int a, int b)
{
    int t = a; a = b; b = t;          /* swaps the copies only */
}

void swap(int *a, int *b)
{
    int t = *a; *a = *b; *b = t;      /* swaps the caller's variables */
}

int main(void)
{
    int x = 1, y = 2;
    swap_wrong(x, y);
    printf("after swap_wrong: x = %d, y = %d\n", x, y);
    swap(&x, &y);
    printf("after swap      : x = %d, y = %d\n", x, y);
    return 0;
}
```

### Example 3: Returning several results through output parameters  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

/* Returns 1 on success; quotient and remainder are written through pointers */
int divide(int dividend, int divisor, int *quotient, int *remainder)
{
    if (divisor == 0)
        return 0;
    *quotient = dividend / divisor;
    *remainder = dividend % divisor;
    return 1;
}

void min_max_avg(int a, int b, int c, int *min, int *max, double *avg)
{
    *min = a; *max = a;
    if (b < *min) *min = b;
    if (c < *min) *min = c;
    if (b > *max) *max = b;
    if (c > *max) *max = c;
    *avg = (a + b + c) / 3.0;
}

int main(void)
{
    int q, r;
    if (divide(47, 5, &q, &r))
        printf("47 / 5 = %d remainder %d\n", q, r);
    if (!divide(10, 0, &q, &r))
        printf("10 / 0: cannot divide\n");

    int lo, hi;
    double avg;
    min_max_avg(72, 95, 64, &lo, &hi, &avg);
    printf("min = %d, max = %d, average = %.2f\n", lo, hi, avg);
    return 0;
}
```

## Practice

1. Write `void to_hours_minutes(int total_minutes, int *h, int *m)`.
2. Write `void sort_three(int *a, int *b, int *c)` that puts three numbers in ascending order.
3. Write a function that returns the area of a circle and also gives its circumference through a pointer.
4. Explain in your own words why `swap_wrong` does not work.

---

[⬅ Day 032](../Day-032-Functions-Definition-Declaration-and-Calling/README.md) · [🏠 Home](../README.md) · [Day 034 ➡](../Day-034-Scope-and-Lifetime-of-Variables/README.md)
