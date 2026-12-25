# Day 020 · Practice Day: Simple Programs with Input, Output and Operators

_Basics_

## Putting the basics together
Today there is nothing new: we solve classic beginner problems using variables, input, output, operators and math functions. For each problem follow these steps:
1. **Understand** the input and the expected output.
2. Write the **formula** or steps on paper.
3. Choose **types** (int or double?).
4. Write the code, compile with `-Wall -Wextra`, test with simple values you can check by hand.

## Problem list (solved below or in practice)
- Simple and compound interest
- Temperature conversion
- Area and perimeter of shapes
- Swap, reverse digits, sum of digits
- Electricity bill and salary calculation
- Distance, speed and time
- Ohm's law and power

## Examples

### Example 1: Simple interest, temperature and area of a triangle  ([`example_1.c`](example_1.c))

```c
// Input: 25000 8.5 3
// Input: 37.5
// Input: 5 6 7
#include <stdio.h>
#include <math.h>

int main(void)
{
    double p, r, t;
    printf("Principal, rate, time: ");
    scanf("%lf %lf %lf", &p, &r, &t);
    printf("\nSimple interest = %.2f\n", p * r * t / 100);

    double c;
    printf("Temperature in Celsius: ");
    scanf("%lf", &c);
    printf("\n%.1f C = %.1f F = %.2f K\n", c, c * 9 / 5 + 32, c + 273.15);

    double a, b, s;
    printf("Sides of a triangle: ");
    scanf("%lf %lf %lf", &a, &b, &s);
    double half = (a + b + s) / 2;                      /* Heron's formula */
    printf("\nArea = %.3f\n", sqrt(half * (half - a) * (half - b) * (half - s)));
    return 0;
}
```

### Example 2: Gross salary from basic pay  ([`example_2.c`](example_2.c))

```c
// Input: 45000
#include <stdio.h>

int main(void)
{
    double basic;
    printf("Basic salary: ");
    scanf("%lf", &basic);

    double hra = 0.20 * basic;     /* house rent allowance */
    double da  = 0.42 * basic;     /* dearness allowance */
    double pf  = 0.12 * basic;     /* provident fund (deduction) */
    double gross = basic + hra + da;

    printf("\n%-15s %10.2f\n", "Basic", basic);
    printf("%-15s %10.2f\n", "HRA (20%)", hra);
    printf("%-15s %10.2f\n", "DA (42%)", da);
    printf("%-15s %10.2f\n", "Gross", gross);
    printf("%-15s %10.2f\n", "PF (12%)", pf);
    printf("%-15s %10.2f\n", "Net salary", gross - pf);
    return 0;
}
```

### Example 3: Ohm's law and power for a resistor network  ([`example_3.c`](example_3.c))

```c
// Input: 12 100 220
#include <stdio.h>

int main(void)
{
    double V, R1, R2;
    printf("Supply voltage and two resistances (ohm): ");
    scanf("%lf %lf %lf", &V, &R1, &R2);

    double Rs = R1 + R2;
    double Rp = R1 * R2 / (R1 + R2);

    printf("\nSeries  : R = %.2f ohm, I = %.4f A, P = %.4f W\n", Rs, V / Rs, V * V / Rs);
    printf("Parallel: R = %.2f ohm, I = %.4f A, P = %.4f W\n", Rp, V / Rp, V * V / Rp);
    printf("Voltage across R1 in series: %.3f V (voltage divider)\n", V * R1 / Rs);
    return 0;
}
```

## Practice

1. Read the radius of a sphere and print its surface area and volume.
2. Read distance (km) and time (minutes) and print the speed in km/h and m/s.
3. Read a 3-digit number and check if it is a palindrome using only `/` and `%`.
4. Read marks of 5 subjects and print the total, percentage and average.
5. A motor of 5 HP runs 6 hours a day. Find the energy used in a 30-day month (1 HP = 746 W) and the bill at Rs 7 per unit.

---

[⬅ Day 019](../Day-019-The-Math-Library-math-h/README.md) · [🏠 Home](../README.md) · [Day 021 ➡](../Day-021-Decision-Making-if-and-if-else/README.md)
