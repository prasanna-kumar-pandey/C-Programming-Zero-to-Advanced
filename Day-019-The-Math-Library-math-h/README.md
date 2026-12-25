# Day 019 · The Math Library: math.h

_Basics_

## Using math.h
`#include <math.h>` and on Linux link with **`-lm`**: `gcc prog.c -o prog -lm`. All functions take and return `double` (there are `float` versions with an `f` suffix: `sqrtf`, `sinf`).

| Function | Meaning |
|----------|---------|
| `sqrt(x)`, `cbrt(x)` | square root, cube root |
| `pow(x, y)` | xʸ |
| `exp(x)`, `log(x)`, `log10(x)`, `log2(x)` | eˣ, ln x, log₁₀ x, log₂ x |
| `sin`, `cos`, `tan` | trigonometry, **angles in radians** |
| `asin`, `acos`, `atan`, `atan2(y, x)` | inverse trig (`atan2` gives the correct quadrant) |
| `sinh`, `cosh`, `tanh` | hyperbolic |
| `fabs(x)` | absolute value of a double (`abs` in stdlib.h is for int) |
| `ceil(x)`, `floor(x)` | round up, round down |
| `round(x)`, `trunc(x)` | round to nearest, drop decimals |
| `fmod(x, y)` | remainder for doubles |
| `hypot(x, y)` | √(x² + y²) |
| `fmax`, `fmin` | larger / smaller |

## Degrees and radians
radians = degrees × π / 180. π is not in standard C; use `const double PI = acos(-1.0);` or `3.14159265358979`.

## Special values
`sqrt(-1)` gives **NaN** (not a number), `1.0/0` gives **inf**. Check with `isnan()` and `isinf()`.

## Examples

### Example 1: The main math functions  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <math.h>

int main(void)
{
    const double PI = acos(-1.0);
    double x = 2.0;

    printf("sqrt(2)      = %f\n", sqrt(x));
    printf("cbrt(27)     = %f\n", cbrt(27));
    printf("pow(2, 10)   = %f\n", pow(2, 10));
    printf("exp(1)       = %f\n", exp(1));
    printf("log(e)       = %f\n", log(exp(1)));
    printf("log10(1000)  = %f\n", log10(1000));
    printf("sin(30 deg)  = %f\n", sin(30 * PI / 180));
    printf("cos(60 deg)  = %f\n", cos(60 * PI / 180));
    printf("atan2(1, 1)  = %f deg\n", atan2(1, 1) * 180 / PI);
    printf("fabs(-4.5)   = %f\n", fabs(-4.5));
    printf("ceil(4.2) = %.0f, floor(4.8) = %.0f, round(4.5) = %.0f, trunc(-4.7) = %.0f\n",
           ceil(4.2), floor(4.8), round(4.5), trunc(-4.7));
    printf("fmod(10.5, 3) = %f\n", fmod(10.5, 3));
    printf("hypot(3, 4)  = %f\n", hypot(3, 4));
    printf("sqrt(-1) is NaN? %d\n", isnan(sqrt(-1.0)) ? 1 : 0);
    return 0;
}
```

### Example 2: AC circuit: impedance, phase angle and power factor  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <math.h>

int main(void)
{
    const double PI = acos(-1.0);
    double R = 30.0;          /* ohm */
    double L = 0.1;           /* henry */
    double f = 50.0;          /* Hz */
    double V = 230.0;         /* rms volts */

    double XL = 2 * PI * f * L;               /* inductive reactance */
    double Z = hypot(R, XL);                  /* sqrt(R^2 + XL^2) */
    double I = V / Z;
    double phi = atan2(XL, R);                /* radians */
    double pf = cos(phi);

    printf("XL = %.2f ohm\n", XL);
    printf("Z  = %.2f ohm\n", Z);
    printf("I  = %.3f A\n", I);
    printf("Phase angle  = %.2f degrees (current lags)\n", phi * 180 / PI);
    printf("Power factor = %.3f\n", pf);
    printf("Real power   = %.1f W\n", V * I * pf);
    printf("Reactive     = %.1f VAR\n", V * I * sin(phi));
    return 0;
}
```

### Example 3: Compound interest and distance between points  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <math.h>

int main(void)
{
    double principal = 50000, rate = 7.5, years = 5;
    double amount = principal * pow(1 + rate / 100, years);
    printf("Rs %.0f at %.1f%% for %.0f years -> Rs %.2f (interest Rs %.2f)\n",
           principal, rate, years, amount, amount - principal);

    double x1 = 1, y1 = 2, x2 = 7, y2 = 10;
    printf("Distance between (%.0f,%.0f) and (%.0f,%.0f) = %.2f\n", x1, y1, x2, y2, hypot(x2 - x1, y2 - y1));

    /* How many years to double money at 7.5%? n = log(2) / log(1 + r) */
    printf("Money doubles in %.2f years\n", log(2) / log(1 + rate / 100));
    return 0;
}
```

## Practice

1. Read an angle in degrees and print its sin, cos and tan.
2. Compute the roots of a quadratic equation for all three cases (real distinct, equal, complex).
3. Compute the energy stored in a capacitor (½CV²) and an inductor (½LI²).
4. Round 2.675 to two decimal places with `round(x * 100) / 100`. Is the answer what you expect? Why?

---

[⬅ Day 018](../Day-018-Type-Conversion-and-Type-Casting/README.md) · [🏠 Home](../README.md) · [Day 020 ➡](../Day-020-Practice-Day-Simple-Programs-with-Input-Output-and-Operators/README.md)
