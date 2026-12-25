# Day 024 · The while Loop

_Control Flow_

## Loops repeat code
C has three loops: `while`, `do-while` and `for`. Every loop needs:
1. **initialization** of a control variable,
2. a **condition** to continue,
3. an **update** that eventually makes the condition false (otherwise: an **infinite loop**).

## while: check first, then run
```c
int i = 1;            // 1. initialization
while (i <= 5) {      // 2. condition
    printf("%d\n", i);
    i++;              // 3. update
}
```
If the condition is false at the start, the body runs **zero times**.

## When to use while
When you **don't know in advance** how many times to repeat: reading input until a sentinel value, processing the digits of a number, waiting for a sensor value, repeating until an answer is accurate enough.

## Infinite loops
`while (1) { ... }` runs forever unless you `break` or `return`. Used in embedded programs (the main loop of a microcontroller) and servers. If your program hangs, press **Ctrl + C**.

## Examples

### Example 1: Counting, summing and a multiplication table  ([`example_1.c`](example_1.c))

```c
// Input: 7
#include <stdio.h>

int main(void)
{
    int i = 1;
    while (i <= 5) {
        printf("%d ", i);
        i++;
    }
    printf("\n");

    int n = 100, sum = 0, k = 1;
    while (k <= n) {
        sum += k;
        k++;
    }
    printf("Sum of 1..%d = %d (formula: %d)\n", n, sum, n * (n + 1) / 2);

    int t;
    printf("Table of: ");
    scanf("%d", &t);
    printf("\n");
    int j = 1;
    while (j <= 10) {
        printf("%2d x %2d = %3d\n", t, j, t * j);
        j++;
    }
    return 0;
}
```

### Example 2: Digit problems: count, sum, reverse and palindrome  ([`example_2.c`](example_2.c))

```c
// Input: 12321
#include <stdio.h>

int main(void)
{
    long n;
    printf("Enter a number: ");
    scanf("%ld", &n);

    long original = n, reversed = 0;
    int digits = 0, sum = 0;
    if (n < 0) n = -n;
    while (n > 0) {
        int d = n % 10;          /* last digit */
        sum += d;
        reversed = reversed * 10 + d;
        digits++;
        n /= 10;                 /* remove last digit */
    }
    printf("\nDigits: %d, sum of digits: %d, reversed: %ld\n", digits, sum, reversed);
    printf("%ld %s a palindrome\n", original, reversed == (original < 0 ? -original : original) ? "is" : "is not");
    return 0;
}
```

### Example 3: Sentinel loop and input validation  ([`example_3.c`](example_3.c))

```c
// Input: 150
// Input: -20
// Input: 85
// Input: 60
// Input: 0
#include <stdio.h>

int main(void)
{
    int marks, count = 0, total = 0, max = -1;

    printf("Enter marks (0 to stop):\n");
    while (scanf("%d", &marks) == 1 && marks != 0) {
        if (marks < 0 || marks > 100) {
            printf("  %d is invalid, ignored\n", marks);
            continue;                       /* skip to the next input */
        }
        count++;
        total += marks;
        if (marks > max) max = marks;
    }

    if (count > 0)
        printf("Valid entries: %d, average: %.2f, highest: %d\n", count, (double)total / count, max);
    else
        printf("No valid marks entered\n");
    return 0;
}
```

## Practice

1. Print all even numbers from 2 to 50 with a while loop.
2. Find the first power of 2 that is larger than 1,000,000.
3. Read a number and check whether it is an Armstrong number (153 = 1³ + 5³ + 3³).
4. Read numbers until the user enters a negative number, then print the largest and smallest.

---

[⬅ Day 023](../Day-023-The-switch-Statement/README.md) · [🏠 Home](../README.md) · [Day 025 ➡](../Day-025-The-do-while-Loop/README.md)
