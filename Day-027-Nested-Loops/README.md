# Day 027 · Nested Loops

_Control Flow_

## A loop inside a loop
The **inner loop runs completely** for **each** iteration of the outer loop. If the outer loop runs n times and the inner loop m times, the body runs **n × m** times.
```c
for (int row = 1; row <= 3; row++) {        // outer: rows
    for (int col = 1; col <= 4; col++) {    // inner: columns
        printf("* ");
    }
    printf("\n");                           // after each row
}
```

## Uses
- Tables (rows × columns), matrices
- Patterns of stars and numbers
- Comparing every pair of items (sorting, finding duplicates)
- Searching combinations (e.g. all (a, b, c) with a² + b² = c²)

## Tips
- Use different variable names (`i`, `j`, `k` or `row`, `col`).
- The inner loop's limit can depend on the outer variable (`j <= i`): that is how triangles are made.
- `break` only leaves the **innermost** loop.

## Examples

### Example 1: Multiplication table grid  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

int main(void)
{
    printf("    |");
    for (int j = 1; j <= 10; j++)
        printf("%4d", j);
    printf("\n----+----------------------------------------\n");

    for (int i = 1; i <= 10; i++) {
        printf("%3d |", i);
        for (int j = 1; j <= 10; j++)
            printf("%4d", i * j);
        printf("\n");
    }
    return 0;
}
```

### Example 2: Rectangle and right triangle of stars  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int main(void)
{
    int rows = 4, cols = 6;
    for (int i = 1; i <= rows; i++) {
        for (int j = 1; j <= cols; j++)
            printf("* ");
        printf("\n");
    }
    printf("\n");

    int n = 5;
    for (int i = 1; i <= n; i++) {          /* row i has i stars */
        for (int j = 1; j <= i; j++)
            printf("* ");
        printf("\n");
    }
    return 0;
}
```

### Example 3: Searching combinations: Pythagorean triples and coin combinations  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

int main(void)
{
    printf("Pythagorean triples with sides up to 30:\n");
    for (int a = 1; a <= 30; a++)
        for (int b = a; b <= 30; b++)
            for (int c = b; c <= 30; c++)
                if (a * a + b * b == c * c)
                    printf("  (%d, %d, %d)\n", a, b, c);

    int ways = 0;
    for (int fives = 0; fives <= 4; fives++)          /* make Rs 20 from 5, 2 and 1 rupee coins */
        for (int twos = 0; twos <= 10; twos++) {
            int ones = 20 - 5 * fives - 2 * twos;
            if (ones >= 0)
                ways++;
        }
    printf("Ways to make Rs 20 with 5, 2 and 1 rupee coins: %d\n", ways);
    return 0;
}
```

## Practice

1. Print all prime numbers between 1 and 100 (outer loop: numbers, inner loop: divisors).
2. Print a hollow square of stars of size n.
3. Find all 3-digit Armstrong numbers.
4. How many times does the innermost line run in example 3? Make it faster by computing c from a and b.

---

[⬅ Day 026](../Day-026-The-for-Loop/README.md) · [🏠 Home](../README.md) · [Day 028 ➡](../Day-028-Jump-Statements-break-continue-and-goto/README.md)
