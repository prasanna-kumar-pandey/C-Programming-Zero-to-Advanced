/* Day 043 · Matrix Operations
 * Add, multiply and transpose
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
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
