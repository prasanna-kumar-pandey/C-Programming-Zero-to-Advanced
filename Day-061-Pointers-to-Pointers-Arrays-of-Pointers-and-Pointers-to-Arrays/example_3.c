/* Day 061 · Pointers to Pointers, Arrays of Pointers and Pointers to Arrays
 * Pointer to an array and 2D arrays as pointers
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

int main(void)
{
    int m[3][4] = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}};
    int (*row)[4] = m;                    /* pointer to an array of 4 ints */

    printf("m[1][2] = %d, *(*(m + 1) + 2) = %d, row[1][2] = %d\n", m[1][2], *(*(m + 1) + 2), row[1][2]);
    printf("sizeof *row = %zu bytes (one whole row)\n", sizeof *row);

    for (int (*r)[4] = m; r < m + 3; r++) {          /* move row by row */
        int sum = 0;
        for (int *e = *r; e < *r + 4; e++) sum += *e; /* move element by element */
        printf("row %td sum = %d\n", r - m, sum);
    }
    return 0;
}
