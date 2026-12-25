# Day 042 · Two-Dimensional Arrays and Matrices

_Arrays_

## 2D arrays: rows and columns
```c
int m[3][4];                          // 3 rows, 4 columns
int m[2][3] = {{1, 2, 3},
               {4, 5, 6}};
int m[][3]  = {{1, 2, 3}, {4, 5, 6}}; // first size can be left out, the others not
m[1][2] = 9;                          // row 1, column 2
```
Use nested loops: outer for rows, inner for columns.

## Memory: row-major order
A 2D array is stored row after row in one block: `m[0][0], m[0][1], m[0][2], m[1][0], …`. Element `m[i][j]` is at position `i * COLS + j`. Looping row by row (inner loop over columns) is faster because it reads memory in order.

## Passing to a function
The number of **columns must be known**: `void print(int rows, int m[][4])`, or with a C99 variable-length array parameter: `void print(int rows, int cols, int m[rows][cols])`.

## Higher dimensions
`int cube[2][3][4];` — 2 blocks × 3 rows × 4 columns. Rarely needed beyond 3.

## Variable-length arrays (VLA, C99)
`int n = 5; int a[n];` — size decided at run time, stored on the stack. Optional in C11 (MSVC does not support them). Large VLAs can overflow the stack; prefer `malloc` for big or user-controlled sizes.

## Examples

### Example 1: Reading and printing a matrix, row and column sums  ([`example_1.c`](example_1.c))

```c
// Input: 2 3
// Input: 1 2 3
// Input: 4 5 6
#include <stdio.h>

int main(void)
{
    int rows, cols;
    printf("Rows and columns (max 10): ");
    scanf("%d %d", &rows, &cols);
    if (rows < 1 || rows > 10 || cols < 1 || cols > 10) return 1;

    int m[10][10];
    printf("Enter the elements row by row:\n");
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            scanf("%d", &m[i][j]);

    printf("\nMatrix with row sums:\n");
    int col_sum[10] = {0};
    for (int i = 0; i < rows; i++) {
        int row_sum = 0;
        for (int j = 0; j < cols; j++) {
            printf("%5d", m[i][j]);
            row_sum += m[i][j];
            col_sum[j] += m[i][j];
        }
        printf("  | %d\n", row_sum);
    }
    for (int j = 0; j < cols; j++) printf("-----");
    printf("\n");
    for (int j = 0; j < cols; j++) printf("%5d", col_sum[j]);
    printf("  (column sums)\n");
    return 0;
}
```

### Example 2: Marks of students in subjects: a 2D table  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

#define STUDENTS 4
#define SUBJECTS 3

int main(void)
{
    const char *names[STUDENTS] = {"Aditi", "Bharat", "Chirag", "Divya"};
    const char *subjects[SUBJECTS] = {"Maths", "Physics", "Circuits"};
    int marks[STUDENTS][SUBJECTS] = {
        {88, 76, 92},
        {65, 81, 70},
        {93, 89, 95},
        {72, 58, 64}
    };

    printf("%-8s", "Name");
    for (int s = 0; s < SUBJECTS; s++) printf("%9s", subjects[s]);
    printf("%8s\n", "Total");

    int best = 0, best_total = -1;
    for (int i = 0; i < STUDENTS; i++) {
        int total = 0;
        printf("%-8s", names[i]);
        for (int s = 0; s < SUBJECTS; s++) {
            printf("%9d", marks[i][s]);
            total += marks[i][s];
        }
        printf("%8d\n", total);
        if (total > best_total) { best_total = total; best = i; }
    }
    printf("Topper: %s with %d\n", names[best], best_total);

    for (int s = 0; s < SUBJECTS; s++) {
        int hi = 0;
        for (int i = 1; i < STUDENTS; i++)
            if (marks[i][s] > marks[hi][s]) hi = i;
        printf("Highest in %s: %s (%d)\n", subjects[s], names[hi], marks[hi][s]);
    }
    return 0;
}
```

### Example 3: Passing 2D arrays to functions and a 3D array  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

void print_matrix(int rows, int cols, const int m[rows][cols])    /* C99 VLA parameter */
{
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            printf("%4d", m[i][j]);
        printf("\n");
    }
}

int trace(int n, const int m[][3])         /* fixed column count */
{
    int t = 0;
    for (int i = 0; i < n; i++)
        t += m[i][i];
    return t;
}

int main(void)
{
    int a[3][3] = {{2, 0, 1}, {3, 5, 4}, {7, 6, 8}};
    print_matrix(3, 3, a);
    printf("trace = %d\n", trace(3, a));

    /* Row-major memory: the 2D array is one block */
    const int *flat = &a[0][0];
    printf("in memory order:");
    for (int k = 0; k < 9; k++) printf(" %d", flat[k]);
    printf("\n");

    int readings[2][2][3] = {           /* [day][meter][phase] */
        {{230, 231, 229}, {228, 230, 232}},
        {{231, 229, 230}, {233, 231, 230}}
    };
    printf("day 1, meter 1, phase 2 (B): %d V\n", readings[1][1][1]);
    return 0;
}
```

## Practice

1. Read a 3 × 3 matrix and print its transpose.
2. Find the largest element of a matrix and its row and column.
3. Check whether a square matrix is an identity matrix.
4. Print the sum of each diagonal of a square matrix.
5. Store the hourly temperatures of 7 days (7 × 24) and find the hottest hour of the week.

---

[⬅ Day 041](../Day-041-Arrays-and-Functions/README.md) · [🏠 Home](../README.md) · [Day 043 ➡](../Day-043-Matrix-Operations/README.md)
