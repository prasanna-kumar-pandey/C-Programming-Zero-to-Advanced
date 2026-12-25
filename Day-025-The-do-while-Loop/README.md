# Day 025 · The do-while Loop

_Control Flow_

## do-while: run first, then check
```c
do {
    statements;
} while (condition);   // note the semicolon!
```
The body runs **at least once**, even if the condition is false at the start.

## while vs. do-while
| | while | do-while |
|---|---|---|
| Condition checked | before the body (entry-controlled) | after the body (exit-controlled) |
| Minimum runs | 0 | 1 |
| Typical use | unknown repetitions, maybe zero | **menus**, **input validation** ("ask until valid"), games ("play again?") |

## Examples

### Example 1: Menu-driven program with do-while  ([`example_1.c`](example_1.c))

```c
// Input: 1 1000
// Input: 2 300
// Input: 3
// Input: 4
#include <stdio.h>

int main(void)
{
    int choice;
    double balance = 0, amount;

    do {
        printf("\n--- Wallet ---\n1. Add money\n2. Spend\n3. Balance\n4. Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) break;
        switch (choice) {
        case 1:
            scanf("%lf", &amount);
            balance += amount;
            printf("Added %.2f\n", amount);
            break;
        case 2:
            scanf("%lf", &amount);
            if (amount > balance) printf("Not enough balance!\n");
            else { balance -= amount; printf("Spent %.2f\n", amount); }
            break;
        case 3:
            printf("Balance: %.2f\n", balance);
            break;
        case 4:
            printf("Goodbye!\n");
            break;
        default:
            printf("Invalid choice\n");
        }
    } while (choice != 4);
    return 0;
}
```

### Example 2: Ask until the input is valid  ([`example_2.c`](example_2.c))

```c
// Input: 15
// Input: -3
// Input: 9
#include <stdio.h>

int main(void)
{
    int rating;
    do {
        printf("Rate the course (1-10): ");
        scanf("%d", &rating);
        printf("\n");
        if (rating < 1 || rating > 10)
            printf("Please enter a number between 1 and 10.\n");
    } while (rating < 1 || rating > 10);

    printf("Thanks! You rated %d/10.\n", rating);
    return 0;
}
```

### Example 3: do-while runs at least once; while may not run at all  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

int main(void)
{
    int i = 10;

    printf("while: ");
    while (i < 5) {
        printf("%d ", i);
        i++;
    }
    printf("(nothing printed)\n");

    i = 10;
    printf("do-while: ");
    do {
        printf("%d ", i);
        i++;
    } while (i < 5);
    printf("(printed once)\n");

    /* Reversing a number works with do-while even for 0 */
    int n = 0, rev = 0;
    do {
        rev = rev * 10 + n % 10;
        n /= 10;
    } while (n > 0);
    printf("Reverse of 0 = %d\n", rev);
    return 0;
}
```

## Practice

1. Write a number guessing game: the secret is 42; keep asking until the user guesses it, giving "higher/lower" hints.
2. Write a menu for a temperature converter (C→F, F→C, exit) with do-while.
3. Read a PIN; allow at most 3 attempts.
4. Count the digits of a number with do-while so that 0 has 1 digit.

---

[⬅ Day 024](../Day-024-The-while-Loop/README.md) · [🏠 Home](../README.md) · [Day 026 ➡](../Day-026-The-for-Loop/README.md)
