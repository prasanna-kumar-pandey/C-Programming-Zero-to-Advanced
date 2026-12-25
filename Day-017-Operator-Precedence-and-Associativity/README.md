# Day 017 · Operator Precedence and Associativity

_Basics_

## Which operator goes first?
**Precedence** decides which operator is applied first; **associativity** decides the order when operators have the same precedence.

| Precedence (high → low) | Operators | Associativity |
|---|---|---|
| 1 | `()` `[]` `->` `.` postfix `++ --` | left → right |
| 2 | prefix `++ --`, unary `+ -`, `! ~`, `(type)`, `*` (deref), `&` (address), `sizeof` | **right → left** |
| 3 | `* / %` | left → right |
| 4 | `+ -` | left → right |
| 5 | `<< >>` | left → right |
| 6 | `< <= > >=` | left → right |
| 7 | `== !=` | left → right |
| 8 | `&` | left → right |
| 9 | `^` | left → right |
| 10 | `|` | left → right |
| 11 | `&&` | left → right |
| 12 | `||` | left → right |
| 13 | `?:` | **right → left** |
| 14 | `= += -= *= /= %= &= ^= |= <<= >>=` | **right → left** |
| 15 | `,` | left → right |

## Memory aids
- Unary > arithmetic (`* /` before `+ -`) > shift > relational > equality > bitwise (`& ^ |`) > logical (`&& ||`) > ternary > assignment > comma.
- **Bitwise operators are lower than `==`**: `x & 1 == 0` means `x & (1 == 0)`, which is `x & 0`! Write `(x & 1) == 0`.
- `*p++` means `*(p++)`: increment the pointer, not the value.

## Rule of thumb
When in doubt, **use parentheses**. They cost nothing and make code readable.

## Precedence ≠ order of evaluation
In `f() + g()` the compiler may call `g()` first. Precedence only says how the expression is grouped.

## Examples

### Example 1: Evaluating expressions step by step  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

int main(void)
{
    int a = 10, b = 4, c = 3;

    printf("a + b * c       = %d   (b*c first: 10 + 12)\n", a + b * c);
    printf("(a + b) * c     = %d\n", (a + b) * c);
    printf("a - b - c       = %d    (left to right: (10-4)-3)\n", a - b - c);
    printf("a / b * c       = %d    (left to right: (10/4)*3 = 2*3)\n", a / b * c);
    printf("a %% b + c * 2   = %d    (2 + 6)\n", a % b + c * 2);
    printf("a > b && b > c  = %d    (relational before &&)\n", a > b && b > c);
    printf("-a * b          = %d  (unary minus first)\n", -a * b);

    int x, y, z;
    x = y = z = 5;               /* assignment is right to left */
    printf("x = y = z = 5   -> %d %d %d\n", x, y, z);
    return 0;
}
```

### Example 2: The bitwise-vs-comparison trap  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

// WARNING EXPECTED: gcc -Wall says "suggest parentheses around comparison in operand of '&'".
int main(void)
{
    int x = 6;      /* even */

    /* Wrong: == binds tighter than &, so this is x & (1 == 0) = x & 0 = 0 */
    if (x & 1 == 0)
        printf("wrong version says: even\n");
    else
        printf("wrong version says: odd   <- incorrect!\n");

    /* Right */
    if ((x & 1) == 0)
        printf("right version says: even\n");

    int flags = 4;                   /* bit 2 is set */
    printf("flags & 4 != 0   = %d (means flags & (4 != 0) = flags & 1)\n", flags & 4 != 0);
    printf("(flags & 4) != 0 = %d\n", (flags & 4) != 0);
    return 0;
}
```

### Example 3: A formula: quadratic roots with correct precedence  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <math.h>

int main(void)
{
    double a = 2, b = -7, c = 3;
    double d = b * b - 4 * a * c;            /* discriminant */

    /* Wrong: -b + sqrt(d) / 2 * a divides only sqrt(d) and then multiplies by a */
    double wrong = -b + sqrt(d) / 2 * a;
    double root1 = (-b + sqrt(d)) / (2 * a);
    double root2 = (-b - sqrt(d)) / (2 * a);

    printf("Discriminant = %.2f\n", d);
    printf("Wrong root   = %.2f\n", wrong);
    printf("Roots        = %.2f and %.2f\n", root1, root2);
    return 0;
}
```

## Practice

1. Evaluate by hand, then check: `5 + 3 * 2 - 8 / 4 % 3`.
2. Evaluate: `int a = 5, b = 2; a > b ? a : b > 1 ? 10 : 20`.
3. Add parentheses to `x = a * b + c / d - e % f` to show the order the compiler uses.
4. Why does `if (flags & MASK == MASK)` not work? Fix it.

---

[⬅ Day 016](../Day-016-Conditional-Comma-sizeof-and-Other-Operators/README.md) · [🏠 Home](../README.md) · [Day 018 ➡](../Day-018-Type-Conversion-and-Type-Casting/README.md)
