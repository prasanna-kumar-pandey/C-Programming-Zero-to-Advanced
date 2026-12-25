# Day 023 · The switch Statement

_Control Flow_

## switch: choose by an exact value
```c
switch (expression) {      // must be an integer type (int, char, enum)
    case 1:
        statements;
        break;             // leave the switch
    case 2:
    case 3:                // several values share code
        statements;
        break;
    default:               // no case matched (optional, can be anywhere)
        statements;
}
```

## Rules
- The expression and the case labels must be **integers or characters**; no `double`, no strings, no ranges (GCC allows `case 1 ... 5:` as an extension, not standard).
- Case labels must be **constants** and **unique**.
- Without `break`, execution **falls through** into the next case. Sometimes useful, usually a bug. Mark intended fall-through with a comment.
- `default` runs when nothing matches.

## switch vs. else-if
Use `switch` for **menus and exact values** (cleaner and often faster). Use else-if for **ranges and complex conditions**.

## Examples

### Example 1: A simple calculator with switch  ([`example_1.c`](example_1.c))

```c
// Input: 18 * 4
#include <stdio.h>

int main(void)
{
    double a, b;
    char op;
    printf("Enter expression (e.g. 8 + 2): ");
    scanf("%lf %c %lf", &a, &op, &b);
    printf("\n");

    switch (op) {
    case '+':
        printf("%.2f + %.2f = %.2f\n", a, b, a + b);
        break;
    case '-':
        printf("%.2f - %.2f = %.2f\n", a, b, a - b);
        break;
    case '*':
    case 'x':                                  /* two symbols, same code */
        printf("%.2f * %.2f = %.2f\n", a, b, a * b);
        break;
    case '/':
        if (b == 0)
            printf("Error: division by zero\n");
        else
            printf("%.2f / %.2f = %.2f\n", a, b, a / b);
        break;
    default:
        printf("Unknown operator '%c'\n", op);
    }
    return 0;
}
```

### Example 2: Day name, vowel check and month days  ([`example_2.c`](example_2.c))

```c
// Input: 3
// Input: e
// Input: 2
#include <stdio.h>

int main(void)
{
    int day;
    printf("Day number (1-7): ");
    scanf("%d", &day);
    switch (day) {
    case 1: printf("\nMonday\n"); break;
    case 2: printf("\nTuesday\n"); break;
    case 3: printf("\nWednesday\n"); break;
    case 4: printf("\nThursday\n"); break;
    case 5: printf("\nFriday\n"); break;
    case 6: case 7: printf("\nWeekend!\n"); break;
    default: printf("\nInvalid day\n");
    }

    char ch;
    printf("A letter: ");
    scanf(" %c", &ch);
    switch (ch) {
    case 'a': case 'e': case 'i': case 'o': case 'u':
    case 'A': case 'E': case 'I': case 'O': case 'U':
        printf("\n%c is a vowel\n", ch);
        break;
    default:
        printf("\n%c is not a vowel\n", ch);
    }

    int month;
    printf("Month number: ");
    scanf("%d", &month);
    switch (month) {
    case 2: printf("\n28 or 29 days\n"); break;
    case 4: case 6: case 9: case 11: printf("\n30 days\n"); break;
    default: printf("\n31 days\n");
    }
    return 0;
}
```

### Example 3: Fall-through: what happens without break  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

int main(void)
{
    int level = 2;
    printf("Permissions for level %d:\n", level);
    switch (level) {          /* intentional fall-through: higher levels get everything below */
    case 3:
        printf("  - delete records\n");
        /* fall through */
    case 2:
        printf("  - edit records\n");
        /* fall through */
    case 1:
        printf("  - view records\n");
        break;
    default:
        printf("  - none\n");
    }
    return 0;
}
```

## Practice

1. Write a menu: 1 = area of circle, 2 = area of rectangle, 3 = area of triangle; read the choice and the dimensions.
2. Convert a grade letter (O, A, B, C, D, F) to grade points using switch.
3. Read a number 1–12 and print the month name.
4. What is printed if `level` is 3 in example 3? And if it is 5?

---

[⬅ Day 022](../Day-022-Else-If-Ladder-and-Nested-if/README.md) · [🏠 Home](../README.md) · [Day 024 ➡](../Day-024-The-while-Loop/README.md)
