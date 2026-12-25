/* Day 042 · Two-Dimensional Arrays and Matrices
 * Reading and printing a matrix, row and column sums
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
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
