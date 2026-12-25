# Day 021 · Decision Making: if and if-else

_Control Flow_

## if
```c
if (condition) {
    statements;      // run only when condition is true (non-zero)
}
```

## if-else
```c
if (marks >= 40) {
    printf("Pass\n");
} else {
    printf("Fail\n");
}
```

## Rules and good habits
- Without braces, **only the next statement** belongs to the `if`. Always use braces, even for one line, to avoid bugs when you add a line later.
- **No semicolon after `if (...)`**: `if (x > 0);` has an empty body, so the block below always runs.
- Any non-zero value is true: `if (count)` = `if (count != 0)`; `if (!found)` = `if (found == 0)`.
- Compare floating values with a tolerance, not `==`.

## The dangling-else problem
An `else` belongs to the **nearest** unmatched `if`, whatever the indentation says. Braces make the intent clear.

## Examples

### Example 1: Pass or fail, even or odd  ([`example_1.c`](example_1.c))

```c
// Input: 57
#include <stdio.h>

int main(void)
{
    int marks;
    printf("Enter marks: ");
    scanf("%d", &marks);
    printf("\n");

    if (marks >= 40) {
        printf("Result: PASS\n");
    } else {
        printf("Result: FAIL\n");
    }

    if (marks % 2 == 0)
        printf("%d is even\n", marks);
    else
        printf("%d is odd\n", marks);

    if (marks == 100) {
        printf("Full marks, excellent!\n");
    }
    return 0;
}
```

### Example 2: Common if mistakes (and the correct versions)  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int main(void)
{
    int x = -5;

    /* Mistake 1: a semicolon after the condition makes an empty if.
       if (x > 0);
           printf("positive\n");      <- would ALWAYS print            */
    if (x > 0) {
        printf("positive\n");
    }

    /* Mistake 2: without braces only the first line is inside the if */
    if (x > 0)
        printf("positive\n");
    printf("This line always runs (it is not part of the if)\n");

    /* Mistake 3: dangling else. The else belongs to the inner if. */
    int a = 1, b = 0;
    if (a) {
        if (b)
            printf("a and b\n");
        else
            printf("a but not b\n");
    }
    return 0;
}
```

### Example 3: Checking a voltage band and a leap year  ([`example_3.c`](example_3.c))

```c
// Input: 248
// Input: 2024
#include <stdio.h>

int main(void)
{
    int volts;
    printf("Supply voltage: ");
    scanf("%d", &volts);
    if (volts < 207 || volts > 253)          /* 230 V +/- 10% */
        printf("\nWARNING: voltage %d V is outside 207-253 V\n", volts);
    else
        printf("\nVoltage %d V is normal\n", volts);

    int year;
    printf("Year: ");
    scanf("%d", &year);
    if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)
        printf("\n%d is a leap year\n", year);
    else
        printf("\n%d is not a leap year\n", year);
    return 0;
}
```

## Practice

1. Read a number and print whether it is positive, negative or zero.
2. Read two numbers and print the larger one using if-else.
3. Read a character and print whether it is a vowel.
4. Read the cost price and selling price and print profit or loss and its amount.

---

[⬅ Day 020](../Day-020-Practice-Day-Simple-Programs-with-Input-Output-and-Operators/README.md) · [🏠 Home](../README.md) · [Day 022 ➡](../Day-022-Else-If-Ladder-and-Nested-if/README.md)
