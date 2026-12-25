# Day 014 · Assignment, Increment and Decrement Operators

_Basics_

## Compound assignment
| Operator | Same as |
|----------|---------|
| `a += b` | `a = a + b` |
| `a -= b` | `a = a - b` |
| `a *= b` | `a = a * b` |
| `a /= b` | `a = a / b` |
| `a %= b` | `a = a % b` |
| `a &= b`, `a |= b`, `a ^= b`, `a <<= b`, `a >>= b` | bitwise versions |

An assignment is also an **expression**: its value is the assigned value, so `a = b = c = 0;` works (right to left).

## Increment and decrement
| Form | Effect | Value of the expression |
|------|--------|-------------------------|
| `++x` (pre-increment) | x = x + 1 **first** | the new value |
| `x++` (post-increment) | x = x + 1 **after** | the old value |
| `--x`, `x--` | same for −1 | |

```c
int x = 5;
int a = x++;   // a = 5, x = 6
int b = ++x;   // x = 7, b = 7
```

## Undefined behaviour warning
Never modify the same variable twice in one expression, or use it again while modifying it: `i = i++;`, `x = x++ + ++x;`, `printf("%d %d", i, i++);`. The result is **undefined**: different compilers print different answers. Interviewers ask these to see if you know they are undefined!

## Examples

### Example 1: Compound assignment operators  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

int main(void)
{
    int balance = 1000;
    printf("Start balance       : %d\n", balance);
    balance += 500;   printf("After deposit (+=)  : %d\n", balance);
    balance -= 200;   printf("After withdraw (-=) : %d\n", balance);
    balance *= 2;     printf("Doubled (*=)        : %d\n", balance);
    balance /= 3;     printf("Divided by 3 (/=)   : %d\n", balance);
    balance %= 100;   printf("Remainder (%%=)      : %d\n", balance);

    int a, b, c;
    a = b = c = 7;            /* chained assignment, right to left */
    printf("a = %d, b = %d, c = %d\n", a, b, c);
    return 0;
}
```

### Example 2: Pre- vs. post-increment  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int main(void)
{
    int x = 5;
    int a = x++;       /* a gets 5, then x becomes 6 */
    printf("a = x++  -> a = %d, x = %d\n", a, x);

    int b = ++x;       /* x becomes 7, then b gets 7 */
    printf("b = ++x  -> b = %d, x = %d\n", b, x);

    int c = x--;       /* c = 7, x = 6 */
    int d = --x;       /* x = 5, d = 5 */
    printf("c = x--  -> c = %d;  d = --x -> d = %d, x = %d\n", c, d, x);

    /* In a for loop on its own line, i++ and ++i do the same thing */
    for (int i = 0; i < 3; ++i)
        printf("i = %d\n", i);
    return 0;
}
```

### Example 3: A running total and counter  ([`example_3.c`](example_3.c))

```c
// Input: 45 60 75 -1
#include <stdio.h>

int main(void)
{
    int reading, count = 0, sum = 0;
    printf("Enter power readings in W (-1 to stop): ");
    while (scanf("%d", &reading) == 1 && reading != -1) {
        sum += reading;
        count++;
    }
    printf("\n%d readings, total = %d W", count, sum);
    if (count > 0)
        printf(", average = %.2f W", (double)sum / count);
    printf("\n");
    return 0;
}
```

## Practice

1. Predict the output: `int x = 10; int y = x++ + 5; printf("%d %d", x, y);`
2. Predict: `int i = 3; int j = --i * 2; printf("%d %d", i, j);`
3. Why is `i = i++ + 1;` undefined? Compile it with `-Wall` and look for "operation may be undefined".
4. Use `*=` in a loop to compute 3¹⁰.

---

[⬅ Day 013](../Day-013-Relational-and-Logical-Operators/README.md) · [🏠 Home](../README.md) · [Day 015 ➡](../Day-015-Bitwise-Operators/README.md)
