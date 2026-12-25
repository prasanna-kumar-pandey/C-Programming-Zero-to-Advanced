/* Day 043 · Matrix Operations
 * Determinant, symmetry and identity check
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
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
