/* Day 043 · Matrix Operations
 * Solving circuit equations with Gaussian elimination
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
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
