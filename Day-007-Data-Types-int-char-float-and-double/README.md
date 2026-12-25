# Day 007 · Data Types: int, char, float and double

_Basics_

## Basic (primary) data types
| Type | Typical size | Stores | Format |
|------|--------------|--------|--------|
| `char` | 1 byte | a character or a small integer (−128…127) | `%c` (char), `%d` (number) |
| `int` | 4 bytes | whole numbers (−2,147,483,648 … 2,147,483,647) | `%d` |
| `float` | 4 bytes | decimal numbers, about **6–7** significant digits | `%f` |
| `double` | 8 bytes | decimal numbers, about **15–16** significant digits | `%f` / `%lf` (scanf) |
| `void` | – | "no value" (functions returning nothing, generic pointers) | – |
| `_Bool` / `bool` | 1 byte | 0 or 1 (`#include <stdbool.h>` for `bool`, `true`, `false`) | `%d` |

Sizes depend on the system; the standard only guarantees minimums. Use `sizeof` to check.

## Derived and user-defined types (later)
- Derived: arrays, pointers, functions
- User-defined: `struct`, `union`, `enum`, `typedef`

## Characters are numbers
A `char` stores the **ASCII code** of the character: `'A'` = 65, `'a'` = 97, `'0'` = 48, `' '` = 32, `'\n'` = 10. So `'A' + 1` is `'B'`, and `'a' - 'A'` = 32.

## Floating point is approximate
`0.1` cannot be stored exactly in binary. `0.1 + 0.2 == 0.3` is **false** in C (and most languages). Compare decimals with a tolerance: `fabs(a - b) < 1e-9`. Prefer **double** over float unless memory is tight (microcontrollers).

## Examples

### Example 1: The basic types, their sizes and values  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <stdbool.h>

int main(void)
{
    char   section = 'B';
    int    roll = 62;
    float  cgpa = 8.75f;           /* f suffix: a float literal */
    double pi = 3.141592653589793;
    bool   passed = true;

    printf("char   : %c  (size %zu byte)\n", section, sizeof section);
    printf("int    : %d  (size %zu bytes)\n", roll, sizeof roll);
    printf("float  : %f  (size %zu bytes)\n", cgpa, sizeof cgpa);
    printf("double : %.15f  (size %zu bytes)\n", pi, sizeof pi);
    printf("bool   : %d  (size %zu byte)\n", passed, sizeof passed);
    return 0;
}
```

### Example 2: Characters and their ASCII codes  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int main(void)
{
    char c = 'A';
    printf("'%c' has ASCII code %d\n", c, c);
    printf("Next letter: %c\n", c + 1);
    printf("Lower case of %c is %c\n", c, c + 32);

    char digit = '7';
    int value = digit - '0';        /* convert a digit character to its number */
    printf("Character '%c' as a number: %d\n", digit, value);

    printf("\nPrintable ASCII table (part):\n");
    for (int code = 65; code <= 74; code++)
        printf("%d=%c  ", code, code);
    printf("\n");
    return 0;
}
```

### Example 3: float vs double precision and comparing decimals  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <math.h>

int main(void)
{
    float  f = 1.0f / 3.0f;
    double d = 1.0 / 3.0;
    printf("float  1/3 = %.20f\n", f);
    printf("double 1/3 = %.20f\n", d);

    double a = 0.1 + 0.2;
    printf("\n0.1 + 0.2 = %.17f\n", a);
    printf("0.1 + 0.2 == 0.3 ?  %s\n", a == 0.3 ? "yes" : "no");
    printf("fabs(a - 0.3) < 1e-9 ?  %s\n", fabs(a - 0.3) < 1e-9 ? "yes" : "no");

    float big = 16777216.0f;        /* 2^24 */
    printf("\nfloat 16777216 + 1 = %.1f (float cannot store it!)\n", big + 1.0f);
    return 0;
}
```

## Practice

1. Print the ASCII codes of your initials.
2. Convert a lowercase letter to uppercase without any library function.
3. Store the charge of an electron (1.602e-19) in a float and a double and print both with `%e`.
4. Why does example 3 show that `float` is a bad choice for money?

---

[⬅ Day 006](../Day-006-Variables-Declaration-Initialization-and-Assignment/README.md) · [🏠 Home](../README.md) · [Day 008 ➡](../Day-008-Type-Modifiers-short-long-signed-unsigned-and-Fixed-Width-Types/README.md)
