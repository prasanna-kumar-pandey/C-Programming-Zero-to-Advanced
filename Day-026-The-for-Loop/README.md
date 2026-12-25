# Day 026 · The for Loop

_Control Flow_

## for: the counting loop
```c
for (initialization; condition; update) {
    statements;
}
```
Order: initialization (once) → condition → body → update → condition → body → … until the condition is false.

```c
for (int i = 1; i <= 10; i++)    // i exists only inside the loop (C99)
    printf("%d ", i);
```

## Variations
```c
for (int i = 10; i >= 1; i--)          // count down
for (int i = 0; i < 100; i += 5)       // step of 5
for (int i = 0, j = 9; i < j; i++, j--)  // two variables (comma operator)
for (;;)                               // infinite loop: all parts optional
```

## Common mistakes
- `for (i = 0; i < 10; i++);` ← the semicolon makes an empty loop body.
- Off-by-one: `<=` vs `<` (an array of 10 elements has indexes 0…9: use `i < 10`).
- Changing the loop variable inside the body.
- Using a `float` as loop counter (rounding errors): count with int and compute the float.

## Which loop?
| Know the number of repetitions? | Use |
|---|---|
| Yes (counting, arrays) | `for` |
| No, maybe zero times | `while` |
| No, at least once | `do-while` |

## Examples

### Example 1: Counting up, down and with steps  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

int main(void)
{
    for (int i = 1; i <= 10; i++)
        printf("%d ", i);
    printf("\n");

    for (int i = 10; i >= 1; i--)
        printf("%d ", i);
    printf("\n");

    for (int i = 0; i <= 50; i += 5)
        printf("%d ", i);
    printf("\n");

    for (int i = 1; i <= 1000; i *= 2)
        printf("%d ", i);
    printf("\n");
    return 0;
}
```

### Example 2: Factorial, power and sum of a series  ([`example_2.c`](example_2.c))

```c
// Input: 6
#include <stdio.h>

int main(void)
{
    int n;
    printf("Enter n: ");
    scanf("%d", &n);
    printf("\n");

    unsigned long long fact = 1;
    for (int i = 2; i <= n; i++)
        fact *= i;
    printf("%d! = %llu\n", n, fact);

    long long power = 1;
    for (int i = 0; i < n; i++)
        power *= 3;
    printf("3^%d = %lld\n", n, power);

    double series = 0;                    /* 1 + 1/2 + 1/3 + ... + 1/n */
    for (int i = 1; i <= n; i++)
        series += 1.0 / i;
    printf("Harmonic sum H(%d) = %.6f\n", n, series);

    double e = 1, term = 1;               /* e = 1 + 1/1! + 1/2! + ... */
    for (int i = 1; i <= 15; i++) {
        term /= i;
        e += term;
    }
    printf("e (15 terms) = %.10f\n", e);
    return 0;
}
```

### Example 3: A table of values: charging of a capacitor  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <math.h>

int main(void)
{
    double V = 12.0, R = 10e3, C = 100e-6;     /* 12 V, 10 kOhm, 100 uF */
    double tau = R * C;                         /* time constant = 1 s */

    printf("Time constant tau = %.2f s\n\n", tau);
    printf("%8s %10s %8s\n", "t (s)", "Vc (V)", "% full");
    for (int k = 0; k <= 10; k++) {            /* count with an int, compute the double */
        double t = k * 0.5;
        double vc = V * (1 - exp(-t / tau));
        printf("%8.1f %10.3f %7.1f%%\n", t, vc, 100 * vc / V);
    }
    return 0;
}
```

## Practice

1. Print the sum of all numbers between 1 and 1000 that are divisible by 3 or 5.
2. Print the first n terms of the Fibonacci series.
3. Compute xⁿ for a double x and integer n (handle negative n).
4. Print a table of sin(θ) and cos(θ) for θ = 0° to 90° in steps of 15°.
5. Compute the value of π using the series π/4 = 1 − 1/3 + 1/5 − 1/7 + … with 1 million terms.

---

[⬅ Day 025](../Day-025-The-do-while-Loop/README.md) · [🏠 Home](../README.md) · [Day 027 ➡](../Day-027-Nested-Loops/README.md)
