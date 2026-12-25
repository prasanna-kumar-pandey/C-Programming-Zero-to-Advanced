# Day 010 · Output with printf: Format Specifiers, Width and Precision

_Basics_

## printf
`printf("format string", values...)` prints text; each `%` placeholder is replaced by the next value.

## Format specifiers
| Specifier | Type | Example output |
|-----------|------|----------------|
| `%d` / `%i` | int | `42` |
| `%u` | unsigned int | `42` |
| `%ld`, `%lld` | long, long long | |
| `%f` | double/float (6 decimals) | `3.141593` |
| `%e` / `%E` | scientific | `3.141593e+00` |
| `%g` | shortest of %f/%e | `3.14159` |
| `%c` | char | `A` |
| `%s` | string | `Hello` |
| `%x` / `%X` / `%o` | hex / HEX / octal | `ff` / `FF` / `377` |
| `%p` | pointer (address) | `0x7ffd...` |
| `%zu` | size_t | |
| `%%` | a % sign | `%` |

## Width, precision and flags: `%[flags][width][.precision]specifier`
| Example | Meaning | Output for 3.14159 / 42 / "EE" |
|---------|---------|------------------|
| `%8.2f` | width 8, 2 decimals, right aligned | `    3.14` |
| `%-8d` | left aligned in 8 | `42      ` |
| `%08d` | pad with zeros | `00000042` |
| `%+d` | always show sign | `+42` |
| `%.3s` | first 3 characters | |
| `%10s` / `%-10s` | right / left aligned string | |
| `%*d` | width taken from an argument | `printf("%*d", 5, 42)` |

`printf` returns the number of characters printed. Other output functions: `puts("text")` (adds a newline), `putchar('c')`.

## Examples

### Example 1: All the common format specifiers  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

int main(void)
{
    int n = 255;
    double x = 31415.926535;
    char ch = 'Z';
    char name[] = "Kurukshetra";

    printf("%%d  : %d\n", n);
    printf("%%u  : %u\n", (unsigned)n);
    printf("%%o  : %o\n", n);
    printf("%%x  : %x   %%X : %X   %%#x : %#x\n", n, n, n);
    printf("%%f  : %f\n", x);
    printf("%%e  : %e\n", x);
    printf("%%g  : %g\n", x);
    printf("%%c  : %c\n", ch);
    printf("%%s  : %s\n", name);
    printf("%%p  : %p\n", (void *)&n);
    int count = printf("This sentence has how many characters?\n");
    printf("printf returned %d\n", count);
    return 0;
}
```

### Example 2: Width, precision and alignment: a neat table  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int main(void)
{
    printf("%-12s|%8s|%10s\n", "Subject", "Marks", "Percent");
    printf("------------+--------+----------\n");
    printf("%-12s|%8d|%9.2f%%\n", "Maths", 88, 88.0);
    printf("%-12s|%8d|%9.2f%%\n", "Physics", 7, 7.0);
    printf("%-12s|%8d|%9.2f%%\n", "Circuits", 92, 92.0);

    printf("\nZero padding: roll no %05d\n", 62);
    printf("Always a sign: %+d and %+d\n", 15, -15);
    printf("First 4 letters: %.4s\n", "Electrical");
    printf("Width from a variable: [%*d]\n", 6, 42);
    printf("Pi to 2, 4 and 8 places: %.2f %.4f %.8f\n", 3.14159265, 3.14159265, 3.14159265);
    return 0;
}
```

### Example 3: puts and putchar  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

int main(void)
{
    puts("puts prints a string and a new line automatically.");
    puts("Second line.");

    for (char c = 'a'; c <= 'z'; c++)
        putchar(c);
    putchar('\n');

    /* Print a number digit by digit with putchar */
    int number = 2025;
    putchar('0' + number / 1000);
    putchar('0' + number / 100 % 10);
    putchar('0' + number / 10 % 10);
    putchar('0' + number % 10);
    putchar('\n');
    return 0;
}
```

## Practice

1. Print a salary slip with labels left-aligned in 20 characters and amounts right-aligned with 2 decimals.
2. Print the numbers 1 to 10 with their squares and cubes in three aligned columns.
3. Print 0.000123 with `%f`, `%e` and `%g`. Which is easiest to read?
4. Print your roll number with 8 digits using zero padding.

---

[⬅ Day 009](../Day-009-Constants-and-Literals/README.md) · [🏠 Home](../README.md) · [Day 011 ➡](../Day-011-Input-with-scanf-getchar-and-Reading-Safely/README.md)
