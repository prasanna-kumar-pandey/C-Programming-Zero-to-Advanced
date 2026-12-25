# Day 005 · Building Blocks: Character Set, Tokens, Keywords, Identifiers and Comments

_Introduction_

## Character set
Letters `A–Z a–z`, digits `0–9`, special symbols `~ ! # % ^ & * ( ) - + = { } [ ] | \ : ; " ' < > , . ? /` and white space.

## Tokens: the smallest units of a program
| Token | Examples |
|-------|----------|
| Keywords | `int`, `return`, `if`, `while` |
| Identifiers | `total`, `marks_in_maths`, `getArea` |
| Constants | `10`, `3.14`, `'A'` |
| String literals | `"Hello"` |
| Operators | `+ - * / % == && ++` |
| Punctuators | `; , { } ( ) [ ]` |

`int total = a + 10;` has 7 tokens: `int`, `total`, `=`, `a`, `+`, `10`, `;`.

## The 32 C89 keywords (cannot be used as names)
```
auto     break    case     char     const    continue default  do
double   else     enum     extern   float    for      goto     if
int      long     register return   short    signed   sizeof   static
struct   switch   typedef  union    unsigned void     volatile while
```
C99 added `inline`, `restrict`, `_Bool`, `_Complex`, `_Imaginary`; C11 added `_Alignas`, `_Alignof`, `_Atomic`, `_Generic`, `_Noreturn`, `_Static_assert`, `_Thread_local`.

## Rules for identifiers (names)
1. Letters, digits and underscore `_` only.
2. Must **not start with a digit**: `2nd` ✗, `second` ✓.
3. No spaces or special symbols: `total marks` ✗, `total-marks` ✗, `total_marks` ✓.
4. Not a keyword: `int` ✗.
5. Case-sensitive: `Sum`, `sum` and `SUM` are three different names.
6. Avoid names starting with `_` and a capital letter or two underscores (reserved for the compiler).

## Naming style
- `snake_case` for variables and functions (common in C): `max_voltage`, `read_sensor()`
- `UPPER_CASE` for macros and constants: `MAX_SIZE`
- Meaningful names: `marks` is better than `m`; loop counters `i, j, k` are fine.

## Comments
```c
// single-line comment (C99+)
/* multi-line
   comment */
```
Comments explain **why**, not what. Don't nest `/* */` comments.

## Examples

### Example 1: Valid and invalid identifiers  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

int main(void)
{
    int marks = 90;
    int Marks = 75;          /* different from marks: C is case-sensitive */
    int total_marks = marks + Marks;
    int _count = 1;
    int student2 = 2;
    /* int 2student = 2;    invalid: starts with a digit       */
    /* int total marks;     invalid: contains a space          */
    /* int float = 3;       invalid: float is a keyword        */
    /* int max-value = 9;   invalid: '-' is the minus operator */

    printf("marks=%d Marks=%d total_marks=%d _count=%d student2=%d\n",
           marks, Marks, total_marks, _count, student2);
    return 0;
}
```

### Example 2: Counting tokens and using comments well  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int main(void)
{
    // Tokens in the next line: int, voltage, =, 230, ;  -> 5 tokens
    int voltage = 230;

    /* Ohm's law: I = V / R.
       We use a double so that the division keeps decimals. */
    double resistance = 46.0;
    double current = voltage / resistance;

    printf("Current = %.2f A\n", current);   // prints 5.00
    return 0;
}
```

### Example 3: sizeof is a keyword (operator), not a function  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

int main(void)
{
    /* sizeof gives the size in bytes; %zu prints a size_t value */
    printf("sizeof(char)   = %zu\n", sizeof(char));
    printf("sizeof(int)    = %zu\n", sizeof(int));
    printf("sizeof(double) = %zu\n", sizeof(double));
    int x = 5;
    printf("sizeof x       = %zu (no parentheses needed for a variable)\n", sizeof x);
    return 0;
}
```

## Practice

1. Which are valid identifiers? `_temp`, `3phase`, `phase3`, `my name`, `voltage$`, `Return`, `return`, `__x`.
2. Count the tokens in: `printf("Sum = %d", a + b);`
3. Write a program with a header comment (name, date, purpose) and a comment on every important line.
4. Why is `/* outer /* inner */ */` a problem?

---

[⬅ Day 004](../Day-004-How-a-C-Program-is-Built-Preprocessing-Compiling-Assembling-Linking/README.md) · [🏠 Home](../README.md) · [Day 006 ➡](../Day-006-Variables-Declaration-Initialization-and-Assignment/README.md)
