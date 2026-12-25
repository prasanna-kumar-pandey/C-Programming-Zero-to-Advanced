# Day 018 · Type Conversion and Type Casting

_Basics_

## Implicit conversion (done automatically)
When an operator gets operands of different types, C converts them to a common type before calculating (the **usual arithmetic conversions**):
```
char, short → int → unsigned int → long → unsigned long → long long → float → double → long double
```
- **Integer promotion**: `char` and `short` become `int` in expressions.
- In `int + double` the int becomes double.
- On assignment the value is converted to the type of the left side: `int x = 3.99;` stores **3** (decimals dropped, not rounded).

## Explicit conversion (casting)
`(type) expression`:
```c
double avg = (double)total / count;   // cast BEFORE dividing
int rounded = (int)(x + 0.5);         // rounding a positive number
```
`(double)(total / count)` is wrong: the integer division already happened.

## Dangerous conversions
| Conversion | Problem |
|------------|---------|
| double → int | decimals lost; out-of-range values are undefined |
| int → char | high bits lost (300 → 44) |
| negative → unsigned | huge number (−1 → 4294967295) |
| comparing signed with unsigned | `-1 < 1u` is **false**! −1 becomes a huge unsigned |
| long long → int | overflow |

`-Wall -Wextra` (and `-Wconversion`) warn about many of these.

## Examples

### Example 1: Implicit conversions in expressions and assignments  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

int main(void)
{
    int i = 7;
    double d = 2.5;
    char c = 'A';

    printf("int + double  = %f  (int converted to double)\n", i + d);
    printf("char + int    = %d   (char promoted to int)\n", c + 1);
    printf("int / int     = %d\n", i / 2);
    printf("int / double  = %f\n", i / 2.0);

    int truncated = (int)3.99;          /* explicit: decimals dropped */
    double widened = i;                 /* implicit: 7 -> 7.0 */
    printf("(int)3.99 = %d, widened = %f\n", truncated, widened);

    int big = 300;
    unsigned char small = (unsigned char)big;      /* 300 - 256 = 44 */
    printf("300 stored in unsigned char = %d\n", small);
    return 0;
}
```

### Example 2: Explicit casting: average, percentage and rounding  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int main(void)
{
    int total = 437, count = 5;

    double wrong1 = total / count;              /* 87.000000: division done in int */
    double wrong2 = (double)(total / count);    /* still 87.0 */
    double right  = (double)total / count;      /* 87.4 */
    printf("wrong1 = %f, wrong2 = %f, right = %f\n", wrong1, wrong2, right);

    int obtained = 341, maximum = 500;
    printf("Percentage = %.2f%%\n", obtained * 100.0 / maximum);

    double values[] = {2.4, 2.5, 2.6, 7.49};
    for (int k = 0; k < 4; k++)
        printf("%.2f -> truncated %d, rounded %d\n", values[k], (int)values[k], (int)(values[k] + 0.5));
    return 0;
}
```

### Example 3: The signed/unsigned comparison trap  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

int main(void)
{
    int a = -1;
    unsigned int b = 1;

    /* a is converted to unsigned: -1 becomes 4294967295, which is > 1 */
    if ((long long)a < (long long)b)          /* correct: compare as signed 64-bit numbers */
        printf("Correct comparison: -1 < 1\n");
    printf("(unsigned)-1 = %u\n", (unsigned)a);

    /* The same trap with sizeof (unsigned) */
    int n = -5;
    if (n < (int)sizeof(int))
        printf("With a cast: %d < sizeof(int)\n", n);
    return 0;
}
```

## Practice

1. Read marks of 3 subjects as integers and print the average with 2 decimals.
2. What is stored in `int x = 'a' + 1.5;`? Explain each conversion.
3. Round a negative number like −2.5 correctly (hint: `round()` from math.h, or subtract 0.5).
4. Compile example 3 without the casts using `-Wall -Wextra`. Which warning appears?

---

[⬅ Day 017](../Day-017-Operator-Precedence-and-Associativity/README.md) · [🏠 Home](../README.md) · [Day 019 ➡](../Day-019-The-Math-Library-math-h/README.md)
