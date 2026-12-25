# Day 028 · Jump Statements: break, continue and goto

_Control Flow_

## break
Leaves the **innermost** loop (or switch) immediately.
```c
for (int i = 2; i < n; i++)
    if (n % i == 0) { is_prime = 0; break; }   // no need to check more
```

## continue
Skips the **rest of the current iteration** and goes to the next one. In a `for` loop the update (`i++`) still runs; in a `while` loop make sure the update is **before** `continue`, or you get an infinite loop.

## goto
Jumps to a label in the same function: `goto cleanup; ... cleanup: ...`. It makes code hard to follow ("spaghetti code") and is avoided in normal code. **Accepted uses in C**: leaving deeply nested loops at once, and jumping to a single **cleanup/error-handling** block at the end of a function (the Linux kernel does this).

## return
Leaves the whole function (from `main`, ends the program). `exit(code)` from `stdlib.h` ends the program from anywhere.

## Examples

### Example 1: break: stop at the first match  ([`example_1.c`](example_1.c))

```c
// Input: 91
#include <stdio.h>

int main(void)
{
    int n;
    printf("Enter a number: ");
    scanf("%d", &n);

    int is_prime = n > 1;
    int divisor = 0;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            is_prime = 0;
            divisor = i;
            break;                  /* found one divisor: stop checking */
        }
    }
    if (is_prime)
        printf("\n%d is prime\n", n);
    else if (divisor)
        printf("\n%d is not prime (divisible by %d)\n", n, divisor);
    else
        printf("\n%d is not prime\n", n);
    return 0;
}
```

### Example 2: continue: skip some values  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int main(void)
{
    printf("Numbers 1-20 that are not multiples of 3: ");
    for (int i = 1; i <= 20; i++) {
        if (i % 3 == 0)
            continue;              /* skip multiples of 3 */
        printf("%d ", i);
    }
    printf("\n");

    double readings[] = {12.5, -1, 13.1, 999, 12.9, -1, 13.4};   /* -1 and 999: sensor errors */
    double sum = 0;
    int valid = 0;
    for (int i = 0; i < 7; i++) {
        if (readings[i] < 0 || readings[i] > 100) {
            printf("Skipping bad reading %.1f\n", readings[i]);
            continue;
        }
        sum += readings[i];
        valid++;
    }
    printf("Average of %d valid readings: %.2f\n", valid, sum / valid);
    return 0;
}
```

### Example 3: goto for leaving nested loops and for cleanup  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

int main(void)
{
    int grid[3][4] = {{3, 8, 1, 9}, {4, 7, 0, 2}, {6, 5, 0, 1}};
    int found_row = -1, found_col = -1;

    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 4; c++)
            if (grid[r][c] == 0) {
                found_row = r;
                found_col = c;
                goto done;          /* leave BOTH loops at once */
            }
done:
    printf("First zero at row %d, column %d\n", found_row, found_col);

    /* The same without goto: a flag checked by the outer loop */
    int found = 0;
    for (int r = 0; r < 3 && !found; r++)
        for (int c = 0; c < 4; c++)
            if (grid[r][c] == 0) {
                printf("(flag version) row %d, column %d\n", r, c);
                found = 1;
                break;
            }
    return 0;
}
```

## Practice

1. Read numbers until the user types 0; skip negative numbers with `continue`; print the sum.
2. Find the smallest number greater than 1000 divisible by 7, 11 and 13 using `break`.
3. Rewrite example 3 using a function that returns as soon as it finds the zero.
4. What goes wrong if `continue` appears before `i++` in a while loop?

---

[⬅ Day 027](../Day-027-Nested-Loops/README.md) · [🏠 Home](../README.md) · [Day 029 ➡](../Day-029-Pattern-Programs/README.md)
