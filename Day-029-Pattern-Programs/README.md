# Day 029 · Pattern Programs

_Control Flow_

## How to solve any pattern
1. Count the **rows** (outer loop).
2. For each row find **what is printed** and **how many**: spaces, stars, numbers, letters.
3. Write each count as a **formula in the row number** `i` (e.g. row i has `n - i` spaces and `2*i - 1` stars).
4. One inner loop per part (spaces loop, then stars loop).

## Patterns in this lesson
Right triangle, inverted triangle, pyramid, diamond, hollow shapes, number triangles, Floyd's triangle, Pascal's triangle and letter patterns. These are asked very often in placement tests.

## Examples

### Example 1: Star patterns: pyramid, inverted pyramid and diamond  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

int main(void)
{
    int n = 5;

    printf("Pyramid:\n");
    for (int i = 1; i <= n; i++) {
        for (int s = 1; s <= n - i; s++) putchar(' ');
        for (int k = 1; k <= 2 * i - 1; k++) putchar('*');
        putchar('\n');
    }

    printf("\nInverted right triangle:\n");
    for (int i = n; i >= 1; i--) {
        for (int k = 1; k <= i; k++) printf("* ");
        putchar('\n');
    }

    printf("\nDiamond:\n");
    for (int i = 1; i <= n; i++) {
        for (int s = 1; s <= n - i; s++) putchar(' ');
        for (int k = 1; k <= 2 * i - 1; k++) putchar('*');
        putchar('\n');
    }
    for (int i = n - 1; i >= 1; i--) {
        for (int s = 1; s <= n - i; s++) putchar(' ');
        for (int k = 1; k <= 2 * i - 1; k++) putchar('*');
        putchar('\n');
    }

    printf("\nHollow square:\n");
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++)
            printf("%c ", (i == 1 || i == n || j == 1 || j == n) ? '*' : ' ');
        putchar('\n');
    }
    return 0;
}
```

### Example 2: Number patterns: Floyd's triangle and Pascal's triangle  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int main(void)
{
    int n = 5;

    printf("Number triangle:\n");
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) printf("%d ", j);
        putchar('\n');
    }

    printf("\nFloyd's triangle:\n");
    int num = 1;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) printf("%3d", num++);
        putchar('\n');
    }

    printf("\nPascal's triangle:\n");
    for (int i = 0; i < n + 1; i++) {
        for (int s = 0; s < n - i; s++) printf("  ");
        int c = 1;                              /* C(i, 0) = 1 */
        for (int j = 0; j <= i; j++) {
            printf("%4d", c);
            c = c * (i - j) / (j + 1);          /* C(i, j+1) from C(i, j) */
        }
        putchar('\n');
    }

    printf("\n0-1 triangle:\n");
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) printf("%d ", (i + j) % 2);
        putchar('\n');
    }
    return 0;
}
```

### Example 3: Letter patterns and a butterfly  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

int main(void)
{
    int n = 5;

    printf("Letters:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j <= i; j++) printf("%c ", 'A' + j);
        putchar('\n');
    }

    printf("\nLetter pyramid:\n");
    for (int i = 0; i < n; i++) {
        for (int s = 0; s < n - i - 1; s++) putchar(' ');
        for (int j = 0; j <= i; j++) putchar('A' + j);
        for (int j = i - 1; j >= 0; j--) putchar('A' + j);
        putchar('\n');
    }

    printf("\nButterfly:\n");
    for (int i = 1; i <= 2 * n - 1; i++) {
        int k = i <= n ? i : 2 * n - i;        /* stars on each side */
        for (int j = 1; j <= k; j++) putchar('*');
        for (int j = 1; j <= 2 * (n - k); j++) putchar(' ');
        for (int j = 1; j <= k; j++) putchar('*');
        putchar('\n');
    }
    return 0;
}
```

## Practice

1. Print a hollow pyramid and a hollow diamond.
2. Print the number pyramid: row i shows 1 2 … i … 2 1, centred.
3. Print the pattern `1`, `2 3`, `4 5 6`, … but with each row reversed.
4. Print a chessboard of `#` and `.` of size 8 × 8.
5. Print the letter X of size n with stars.

---

[⬅ Day 028](../Day-028-Jump-Statements-break-continue-and-goto/README.md) · [🏠 Home](../README.md) · [Day 030 ➡](../Day-030-Number-Programs-Prime-Armstrong-Perfect-Fibonacci-GCD-and-LCM/README.md)
