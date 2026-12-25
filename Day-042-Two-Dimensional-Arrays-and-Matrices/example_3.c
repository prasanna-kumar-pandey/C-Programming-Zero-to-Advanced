/* Day 042 · Two-Dimensional Arrays and Matrices
 * Passing 2D arrays to functions and a 3D array
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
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
