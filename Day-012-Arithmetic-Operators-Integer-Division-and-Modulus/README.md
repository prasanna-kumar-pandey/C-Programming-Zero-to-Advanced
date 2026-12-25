# Day 012 · Arithmetic Operators, Integer Division and Modulus

_Basics_

## Arithmetic operators
| Operator | Meaning | 17 op 5 |
|----------|---------|---------|
| `+` | addition | 22 |
| `-` | subtraction | 12 |
| `*` | multiplication | 85 |
| `/` | division | **3** (integer division!) |
| `%` | remainder (modulus) | 2 |

## Integer division
When **both** operands are integers, `/` throws away the decimal part (truncates toward zero): `7 / 2 = 3`, `-7 / 2 = -3`. To get decimals, make one operand a double: `7 / 2.0 = 3.5` or `(double)a / b`.

## Modulus `%`
- Works only on integers (use `fmod()` for doubles).
- The sign of the result follows the **left** operand: `-7 % 3 = -1`, `7 % -3 = 1`.
- Uses: even/odd (`n % 2`), last digit (`n % 10`), wrap around (`(i + 1) % size`), divisibility.

## Division by zero
Integer division by zero is **undefined behaviour** (usually a crash). Floating division by zero gives `inf` or `nan`. Always check the divisor.

## Unary minus and plus: `-x`, `+x`.

## Examples

### Example 1: All arithmetic operators and integer vs. real division  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

int main(void)
{
    int a = 17, b = 5;
    printf("a + b = %d\n", a + b);
    printf("a - b = %d\n", a - b);
    printf("a * b = %d\n", a * b);
    printf("a / b = %d   (integer division)\n", a / b);
    printf("a %% b = %d   (remainder)\n", a % b);
    printf("a / 5.0 = %.2f (real division)\n", a / 5.0);
    printf("(double)a / b = %.2f\n", (double)a / b);

    printf("\nSigns: -7 / 2 = %d, -7 %% 3 = %d, 7 %% -3 = %d\n", -7 / 2, -7 % 3, 7 % -3);

    int total_marks = 437, subjects = 5;
    printf("\nWrong average: %d\n", total_marks / subjects);
    printf("Right average: %.2f\n", (double)total_marks / subjects);
    return 0;
}
```

### Example 2: Digits of a number with / and %  ([`example_2.c`](example_2.c))

```c
// Input: 4721
#include <stdio.h>

int main(void)
{
    int n;
    printf("Enter a 4-digit number: ");
    scanf("%d", &n);

    int thousands = n / 1000;
    int hundreds  = n / 100 % 10;
    int tens      = n / 10 % 10;
    int units     = n % 10;

    printf("\nDigits: %d %d %d %d\n", thousands, hundreds, tens, units);
    printf("Sum of digits: %d\n", thousands + hundreds + tens + units);
    printf("Reversed: %d%d%d%d\n", units, tens, hundreds, thousands);
    return 0;
}
```

### Example 3: Converting seconds and rupees with / and %  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

int main(void)
{
    int total_seconds = 100000;
    int days    = total_seconds / 86400;
    int hours   = total_seconds % 86400 / 3600;
    int minutes = total_seconds % 3600 / 60;
    int seconds = total_seconds % 60;
    printf("%d seconds = %d days %d h %d min %d s\n", total_seconds, days, hours, minutes, seconds);

    int amount = 2780;
    printf("\nRs %d in notes:\n", amount);
    int notes[] = {2000, 500, 200, 100, 50, 20, 10};
    for (int i = 0; i < 7; i++) {
        if (amount / notes[i] > 0)
            printf("  %4d x %d\n", notes[i], amount / notes[i]);
        amount %= notes[i];
    }
    return 0;
}
```

## Practice

1. Convert a temperature from Celsius to Fahrenheit (F = 9/5·C + 32). Why does `9/5*C` give a wrong result?
2. Read a number of days and print years, weeks and days (ignore leap years).
3. Check whether a number is even or odd using `%`.
4. Read the time in minutes since midnight and print it as HH:MM.

---

[⬅ Day 011](../Day-011-Input-with-scanf-getchar-and-Reading-Safely/README.md) · [🏠 Home](../README.md) · [Day 013 ➡](../Day-013-Relational-and-Logical-Operators/README.md)
