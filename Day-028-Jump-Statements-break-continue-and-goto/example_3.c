/* Day 028 · Jump Statements: break, continue and goto
 * goto for leaving nested loops and for cleanup
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

int main(void)
{
    int grid[3][4] = {{3, 8, 1, 9}, {4, 7, 0, 2}, {6, 5, 0, 1}};
    int found_row = -1, found_col = -1;

    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 4; c++)
            if (grid[r][c] == 0) {
                found_row = r;
                found_col = c;
                goto done;          /* leave BOTH loops at once */
            }
done:
    printf("First zero at row %d, column %d\n", found_row, found_col);

    /* The same without goto: a flag checked by the outer loop */
    int found = 0;
    for (int r = 0; r < 3 && !found; r++)
        for (int c = 0; c < 4; c++)
            if (grid[r][c] == 0) {
                printf("(flag version) row %d, column %d\n", r, c);
                found = 1;
                break;
            }
    return 0;
}
