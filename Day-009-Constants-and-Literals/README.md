# Day 009 · Constants and Literals

_Basics_

## Literals: values written directly in code
| Kind | Examples | Notes |
|------|----------|-------|
| Decimal integer | `100`, `-25` | |
| Octal | `017` (= 15) | starts with **0**: careful, `010` is 8! |
| Hexadecimal | `0x1F`, `0xFF` | starts with `0x` |
| Binary (C23 / GCC extension) | `0b1010` | |
| Suffixes | `100U`, `100L`, `100UL`, `100LL`, `3.14f`, `3.14L` | unsigned, long, float … |
| Floating | `3.14`, `2.5e3` (2500), `1e-6` | type double by default |
| Character | `'A'`, `'\n'`, `'\x41'`, `'\101'` | |
| String | `"Hello"` | an array of char ending with `'\0'` |

## Three ways to create named constants
```c
#define PI 3.14159          // 1. macro: text replacement by the preprocessor (no type, no memory)
const double g = 9.81;      // 2. const variable: has a type, checked by the compiler, read-only
enum { MAX_STUDENTS = 60 }; // 3. enum constant: an int constant usable in array sizes
```
- Use **`const`** for typed values, **`#define`** for things like array sizes in C89 and conditional compilation, **`enum`** for related integer constants.
- Modifying a `const` variable gives a compile error.
- Names of constants are usually in UPPER_CASE.

## Examples

### Example 1: Integer literals in different bases and suffixes  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

int main(void)
{
    int dec = 255, oct = 0377, hex = 0xFF;
    printf("255 in decimal, octal 0377 and hex 0xFF: %d %d %d\n", dec, oct, hex);
    printf("255 printed as octal: %o, hex: %x, HEX: %X, with prefix: %#x\n", dec, dec, dec, dec);
    printf("Careful: 010 is %d, not 10!\n", 010);

    printf("sizeof(100)   = %zu\n", sizeof(100));
    printf("sizeof(100LL) = %zu\n", sizeof(100LL));
    printf("sizeof(3.14)  = %zu (double)\n", sizeof(3.14));
    printf("sizeof(3.14f) = %zu (float)\n", sizeof(3.14f));
    printf("2.5e3 = %.1f, 1e-6 = %f\n", 2.5e3, 1e-6);
    printf("Character literals: %c %c %c\n", 'A', '\x42', '\103');
    return 0;
}
```

### Example 2: #define, const and enum constants  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

#define PI 3.14159265
#define MAX_MARKS 100

enum { DAYS_IN_WEEK = 7, MONTHS_IN_YEAR = 12 };

int main(void)
{
    const double GRAVITY = 9.81;          /* m/s^2 */
    const int FREQUENCY_HZ = 50;          /* Indian grid frequency */

    double radius = 0.5;
    printf("Area of circle   : %.4f\n", PI * radius * radius);
    printf("Weight of 70 kg  : %.1f N\n", 70 * GRAVITY);
    printf("Time period      : %.3f s\n", 1.0 / FREQUENCY_HZ);
    printf("Max marks        : %d\n", MAX_MARKS);
    printf("Hours in a week  : %d\n", DAYS_IN_WEEK * 24);

    int monthly_bills[MONTHS_IN_YEAR] = {0};   /* enum constant as an array size */
    printf("Months stored    : %zu\n", sizeof monthly_bills / sizeof monthly_bills[0]);

    /* GRAVITY = 10;   error: assignment of read-only variable 'GRAVITY' */
    return 0;
}
```

### Example 3: Macro pitfall: why parentheses matter  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

#define SQUARE_BAD(x)  x * x
#define SQUARE(x)      ((x) * (x))

int main(void)
{
    int a = 3;
    printf("SQUARE_BAD(a + 1) = %d   (expands to a + 1 * a + 1 = 7)\n", SQUARE_BAD(a + 1));
    printf("SQUARE(a + 1)     = %d  (expands to ((a + 1) * (a + 1)) = 16)\n", SQUARE(a + 1));
    printf("100 / SQUARE(5)   = %d\n", 100 / SQUARE(5));
    return 0;
}
```

## Practice

1. Print 2025 in decimal, octal and hexadecimal.
2. Define constants for the speed of light and Planck's constant and compute the energy of a photon of wavelength 500 nm (E = hc/λ).
3. Why does `#define AREA(r) 3.14 * r * r` give a wrong answer for `AREA(2 + 1)`? Fix it.
4. Try to change a `const` variable and read the compiler error.

---

[⬅ Day 008](../Day-008-Type-Modifiers-short-long-signed-unsigned-and-Fixed-Width-Types/README.md) · [🏠 Home](../README.md) · [Day 010 ➡](../Day-010-Output-with-printf-Format-Specifiers-Width-and-Precision/README.md)
