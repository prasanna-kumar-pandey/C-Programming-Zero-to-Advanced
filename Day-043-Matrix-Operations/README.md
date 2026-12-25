# Day 043 · Matrix Operations

_Arrays_

## Operations
| Operation | Rule | Condition |
|-----------|------|-----------|
| Addition | C[i][j] = A[i][j] + B[i][j] | same size |
| Scalar multiply | C[i][j] = k · A[i][j] | – |
| Transpose | T[j][i] = A[i][j] | – |
| **Multiplication** | C[i][j] = Σₖ A[i][k] · B[k][j] | columns of A = rows of B |
| Determinant (3×3) | expansion along the first row | square |
| Symmetric | A = Aᵀ | square |

Multiplication of an (m×n) by an (n×p) matrix gives (m×p) and needs three nested loops (m·n·p multiplications). Matrix multiplication is **not commutative**: AB ≠ BA in general.

## Applications
Circuit analysis (nodal equations), transformations in graphics, the Y-bus matrix in power systems, solving linear equations with Gaussian elimination.

## Examples

### Example 1: Add, multiply and transpose  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

void print(int r, int c, const int m[r][c])
{
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) printf("%5d", m[i][j]);
        printf("\n");
    }
}

int main(void)
{
    int A[2][3] = {{1, 2, 3}, {4, 5, 6}};
    int B[3][2] = {{7, 8}, {9, 10}, {11, 12}};
    int C[2][2] = {{0}};
    int AT[3][2], S[2][3];

    for (int i = 0; i < 2; i++)                    /* multiplication: 2x3 times 3x2 */
        for (int j = 0; j < 2; j++)
            for (int k = 0; k < 3; k++)
                C[i][j] += A[i][k] * B[k][j];

    for (int i = 0; i < 2; i++)                    /* transpose and A + A */
        for (int j = 0; j < 3; j++) {
            AT[j][i] = A[i][j];
            S[i][j] = A[i][j] + A[i][j];
        }

    printf("A x B =\n"); print(2, 2, C);
    printf("A transpose =\n"); print(3, 2, AT);
    printf("A + A =\n"); print(2, 3, S);
    return 0;
}
```

### Example 2: Determinant, symmetry and identity check  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

double det3(const double m[3][3])
{
    return m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1])
         - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0])
         + m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
}

int is_symmetric(int n, const double m[n][n])
{
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (m[i][j] != m[j][i]) return 0;
    return 1;
}

int main(void)
{
    double A[3][3] = {{2, -1, 0}, {-1, 2, -1}, {0, -1, 2}};
    double I[3][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    printf("det(A) = %.2f, A symmetric: %d\n", det3(A), is_symmetric(3, A));
    printf("det(I) = %.2f\n", det3(I));

    int identity = 1;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (I[i][j] != (i == j)) identity = 0;
    printf("I is the identity matrix: %d\n", identity);
    return 0;
}
```

### Example 3: Solving circuit equations with Gaussian elimination  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <math.h>

#define N 3

/* Solves A x = b by Gaussian elimination with partial pivoting. Returns 0 if singular. */
int solve(double A[N][N], double b[N], double x[N])
{
    for (int col = 0; col < N; col++) {
        int pivot = col;
        for (int r = col + 1; r < N; r++)
            if (fabs(A[r][col]) > fabs(A[pivot][col])) pivot = r;
        if (fabs(A[pivot][col]) < 1e-12) return 0;
        for (int k = 0; k < N; k++) {                    /* swap rows */
            double t = A[col][k]; A[col][k] = A[pivot][k]; A[pivot][k] = t;
        }
        double t = b[col]; b[col] = b[pivot]; b[pivot] = t;

        for (int r = col + 1; r < N; r++) {              /* eliminate below */
            double f = A[r][col] / A[col][col];
            for (int k = col; k < N; k++) A[r][k] -= f * A[col][k];
            b[r] -= f * b[col];
        }
    }
    for (int i = N - 1; i >= 0; i--) {                   /* back substitution */
        double s = b[i];
        for (int k = i + 1; k < N; k++) s -= A[i][k] * x[k];
        x[i] = s / A[i][i];
    }
    return 1;
}

int main(void)
{
    /* Mesh analysis of a 3-loop circuit: R * I = V */
    double R[N][N] = {{15, -5, 0}, {-5, 20, -10}, {0, -10, 25}};
    double V[N] = {50, 0, -20};
    double I[N];
    if (solve(R, V, I))
        for (int k = 0; k < N; k++)
            printf("Mesh current I%d = %.4f A\n", k + 1, I[k]);
    return 0;
}
```

## Practice

1. Multiply two matrices read from the user, after checking that the sizes are compatible.
2. Compute A² and check whether A is idempotent (A² = A).
3. Rotate a square matrix by 90 degrees clockwise.
4. Print a matrix in spiral order.
5. Solve a 3-equation nodal analysis problem with the `solve` function of example 3.

---

[⬅ Day 042](../Day-042-Two-Dimensional-Arrays-and-Matrices/README.md) · [🏠 Home](../README.md) · [Day 044 ➡](../Day-044-Searching-Linear-Search-and-Binary-Search/README.md)
