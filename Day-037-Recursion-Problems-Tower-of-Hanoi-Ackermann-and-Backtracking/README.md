# Day 037 · Recursion Problems: Tower of Hanoi, Ackermann and Backtracking

_Functions_

## Classic recursion problems
| Problem | Recursive idea |
|---------|----------------|
| **Tower of Hanoi** | move n−1 disks to the spare rod, move the biggest, move n−1 on top: 2ⁿ − 1 moves |
| **Combinations nCr** | C(n, r) = C(n−1, r−1) + C(n−1, r) |
| **Ackermann** | grows faster than any loop-based function: a test of deep recursion |
| **Indirect recursion** | `is_even(n)` calls `is_odd(n−1)` and vice versa |
| **Backtracking** | try a choice, recurse, undo the choice (N-Queens, subsets, permutations, Sudoku) |

## Thinking recursively
1. Assume the function already works for smaller inputs ("leap of faith").
2. Express the answer for n using answers for smaller n.
3. Write the base case(s).
4. Check that every call moves towards a base case.

## Examples

### Example 1: Tower of Hanoi  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

int moves = 0;

void hanoi(int n, char from, char to, char spare)
{
    if (n == 0)
        return;
    hanoi(n - 1, from, spare, to);           /* move n-1 disks out of the way */
    printf("Move disk %d from %c to %c\n", n, from, to);
    moves++;
    hanoi(n - 1, spare, to, from);           /* put them back on top */
}

int main(void)
{
    int disks = 3;
    hanoi(disks, 'A', 'C', 'B');
    printf("Total moves: %d (2^%d - 1 = %d)\n", moves, disks, (1 << disks) - 1);
    return 0;
}
```

### Example 2: nCr, indirect recursion and Ackermann  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

long long nCr(int n, int r)
{
    if (r == 0 || r == n) return 1;
    return nCr(n - 1, r - 1) + nCr(n - 1, r);
}

int is_odd(int n);
int is_even(int n) { return n == 0 ? 1 : is_odd(n - 1); }   /* indirect recursion */
int is_odd(int n)  { return n == 0 ? 0 : is_even(n - 1); }

int ackermann(int m, int n)
{
    if (m == 0) return n + 1;
    if (n == 0) return ackermann(m - 1, 1);
    return ackermann(m - 1, ackermann(m, n - 1));
}

int main(void)
{
    printf("Row 6 of Pascal's triangle with nCr: ");
    for (int r = 0; r <= 6; r++)
        printf("%lld ", nCr(6, r));
    printf("\n7 is %s, 10 is %s\n", is_even(7) ? "even" : "odd", is_even(10) ? "even" : "odd");
    printf("ackermann(2, 3) = %d, ackermann(3, 3) = %d\n", ackermann(2, 3), ackermann(3, 3));
    return 0;
}
```

### Example 3: Backtracking: N-Queens and all subsets  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <stdlib.h>

#define N 6
int col_of_row[N];
int solutions = 0;

int safe(int row, int col)
{
    for (int r = 0; r < row; r++) {
        int c = col_of_row[r];
        if (c == col || abs(c - col) == row - r)    /* same column or diagonal */
            return 0;
    }
    return 1;
}

void place(int row)
{
    if (row == N) {                                 /* all queens placed */
        solutions++;
        if (solutions == 1) {
            printf("First solution for %d queens:\n", N);
            for (int r = 0; r < N; r++) {
                for (int c = 0; c < N; c++)
                    printf("%c ", col_of_row[r] == c ? 'Q' : '.');
                printf("\n");
            }
        }
        return;
    }
    for (int c = 0; c < N; c++)
        if (safe(row, c)) {
            col_of_row[row] = c;                    /* choose */
            place(row + 1);                         /* explore; the next loop step "un-chooses" */
        }
}

void subsets(const int *items, int n, int index, int *chosen, int count)
{
    if (index == n) {
        printf("{ ");
        for (int i = 0; i < count; i++) printf("%d ", chosen[i]);
        printf("} ");
        return;
    }
    subsets(items, n, index + 1, chosen, count);            /* without items[index] */
    chosen[count] = items[index];
    subsets(items, n, index + 1, chosen, count + 1);        /* with items[index] */
}

int main(void)
{
    place(0);
    printf("Total solutions: %d\n\n", solutions);

    int items[] = {1, 2, 3}, chosen[3];
    printf("Subsets of {1, 2, 3}: ");
    subsets(items, 3, 0, chosen, 0);
    printf("\n");
    return 0;
}
```

## Practice

1. Print the moves of Tower of Hanoi for 4 disks and count them.
2. Write a recursive function that prints all binary strings of length n.
3. Count the number of ways to climb n stairs taking 1 or 2 steps at a time (it is Fibonacci!).
4. Solve 8-Queens and print the number of solutions (92).

---

[⬅ Day 036](../Day-036-Recursion-Functions-that-Call-Themselves/README.md) · [🏠 Home](../README.md) · [Day 038 ➡](../Day-038-Multi-File-Programs-and-Header-Files/README.md)
