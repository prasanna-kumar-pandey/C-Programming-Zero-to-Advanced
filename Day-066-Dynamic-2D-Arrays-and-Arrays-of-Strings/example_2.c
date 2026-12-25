/* Day 066 · Dynamic 2D Arrays and Arrays of Strings
 * One contiguous block: flat indexing and the VLA-pointer trick
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int rows = 3, cols = 5;

    int *flat = malloc(rows * cols * sizeof *flat);       /* method 2 */
    if (!flat) return 1;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            flat[i * cols + j] = i * j;
    printf("flat[2][4] = %d\n", flat[2 * cols + 4]);
    free(flat);

    int (*grid)[cols] = malloc(rows * sizeof *grid);      /* method 3: pointer to rows of 'cols' ints */
    if (!grid) return 1;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            grid[i][j] = i + j;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) printf("%3d", grid[i][j]);
        printf("\n");
    }
    free(grid);                                           /* a single free */
    return 0;
}
