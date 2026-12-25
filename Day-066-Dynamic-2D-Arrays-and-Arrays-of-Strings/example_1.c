/* Day 066 · Dynamic 2D Arrays and Arrays of Strings
 * Matrix with an array of row pointers
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>
#include <stdlib.h>

double **matrix_new(int rows, int cols)
{
    double **m = malloc(rows * sizeof *m);
    if (!m) return NULL;
    for (int i = 0; i < rows; i++) {
        m[i] = calloc(cols, sizeof *m[i]);
        if (!m[i]) {                        /* clean up what was allocated so far */
            while (--i >= 0) free(m[i]);
            free(m);
            return NULL;
        }
    }
    return m;
}

void matrix_free(double **m, int rows)
{
    for (int i = 0; i < rows; i++) free(m[i]);
    free(m);
}

int main(void)
{
    int r = 3, c = 4;
    double **m = matrix_new(r, c);
    if (!m) return 1;
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            m[i][j] = (i + 1) * 10 + j;
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) printf("%6.1f", m[i][j]);
        printf("\n");
    }
    matrix_free(m, r);
    return 0;
}
