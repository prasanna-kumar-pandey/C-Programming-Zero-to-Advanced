# Day 013 · Relational and Logical Operators

_Basics_

## Relational (comparison) operators
`<  >  <=  >=  ==  !=` — the result is **1 (true)** or **0 (false)**, of type int.

⚠️ `=` assigns, `==` compares. `if (x = 5)` assigns 5 and is always true. Some programmers write `if (5 == x)` so that the mistake `5 = x` is a compile error.

## Logical operators
| Operator | Meaning | True when |
|----------|---------|-----------|
| `&&` | AND | both are true |
| `||` | OR | at least one is true |
| `!` | NOT | the operand is false |

## Truth in C
**0 is false, every non-zero value is true.** `if (n)` means `if (n != 0)`. `!5` is 0, `!0` is 1.

## Short-circuit evaluation
- `a && b`: if `a` is false, `b` is **not evaluated**.
- `a || b`: if `a` is true, `b` is **not evaluated**.
Useful for safety: `if (d != 0 && n / d > 2)` never divides by zero.

## Don't chain comparisons
`if (10 < x < 20)` is **wrong**: it means `(10 < x) < 20`, i.e. `0 or 1 < 20`, always true. Write `if (x > 10 && x < 20)`.

## Examples

### Example 1: Comparison results are 1 or 0  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

// WARNING EXPECTED: gcc -Wall warns about "10 < x < 20" below. That is the point of the example.
int main(void)
{
    int a = 10, b = 20;
    printf("a <  b : %d\n", a < b);
    printf("a >  b : %d\n", a > b);
    printf("a <= 10: %d\n", a <= 10);
    printf("a == b : %d\n", a == b);
    printf("a != b : %d\n", a != b);

    int x = 25;
    printf("\nWrong: 10 < x < 20 gives %d\n", 10 < x < 20);    /* (10 < 25) = 1, then 1 < 20 = 1 */
    printf("Right: x > 10 && x < 20 gives %d\n", x > 10 && x < 20);
    return 0;
}
```

### Example 2: Logical operators: eligibility checks  ([`example_2.c`](example_2.c))

```c
// Input: 82 8.1 0
#include <stdio.h>

int main(void)
{
    int attendance;
    double cgpa;
    int has_backlog;

    printf("Attendance %%, CGPA and backlog (1/0): ");
    scanf("%d %lf %d", &attendance, &cgpa, &has_backlog);

    int can_sit_exam = attendance >= 75;
    int placement_eligible = cgpa >= 7.0 && !has_backlog;
    int scholarship = cgpa >= 9.0 || (cgpa >= 8.0 && attendance >= 90);

    printf("\nCan sit the exam      : %s\n", can_sit_exam ? "Yes" : "No");
    printf("Placement eligible    : %s\n", placement_eligible ? "Yes" : "No");
    printf("Scholarship           : %s\n", scholarship ? "Yes" : "No");
    return 0;
}
```

### Example 3: Short-circuit evaluation in action  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

int check(const char *name, int value)
{
    printf("  evaluating %s\n", name);
    return value;
}

int main(void)
{
    printf("0 && B:\n");
    if (check("A", 0) && check("B", 1)) { }
    printf("1 || B:\n");
    if (check("A", 1) || check("B", 0)) { }

    int n = 10, d = 0;
    if (d != 0 && n / d > 2)                 /* the division is never done */
        printf("big ratio\n");
    else
        printf("Safe: division skipped because d is 0\n");

    printf("!5 = %d, !0 = %d, !!7 = %d\n", !5, !0, !!7);
    return 0;
}
```

## Practice

1. Read a year and check if it is a leap year: divisible by 4 and not by 100, or divisible by 400.
2. Read three sides and check whether they can form a triangle.
3. A voter must be at least 18 and an Indian citizen. Write the condition.
4. What does `if (x = 0)` do? Why does it never run its block?

---

[⬅ Day 012](../Day-012-Arithmetic-Operators-Integer-Division-and-Modulus/README.md) · [🏠 Home](../README.md) · [Day 014 ➡](../Day-014-Assignment-Increment-and-Decrement-Operators/README.md)
