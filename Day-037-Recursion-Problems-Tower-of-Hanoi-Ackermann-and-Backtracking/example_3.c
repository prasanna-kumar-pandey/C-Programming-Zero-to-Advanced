/* Day 037 · Recursion Problems: Tower of Hanoi, Ackermann and Backtracking
 * Backtracking: N-Queens and all subsets
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <stdlib.h>

#define N 6
int col_of_row[N];
int solutions = 0;

int safe(int row, int col)
{
    for (int r = 0; r < row; r++) {
        int c = col_of_row[r];
        if (c == col || abs(c - col) == row - r)    /* same column or diagonal */
            return 0;
    }
    return 1;
}

void place(int row)
{
    if (row == N) {                                 /* all queens placed */
        solutions++;
        if (solutions == 1) {
            printf("First solution for %d queens:\n", N);
            for (int r = 0; r < N; r++) {
                for (int c = 0; c < N; c++)
                    printf("%c ", col_of_row[r] == c ? 'Q' : '.');
                printf("\n");
            }
        }
        return;
    }
    for (int c = 0; c < N; c++)
        if (safe(row, c)) {
            col_of_row[row] = c;                    /* choose */
            place(row + 1);                         /* explore; the next loop step "un-chooses" */
        }
}

void subsets(const int *items, int n, int index, int *chosen, int count)
{
    if (index == n) {
        printf("{ ");
        for (int i = 0; i < count; i++) printf("%d ", chosen[i]);
        printf("} ");
        return;
    }
    subsets(items, n, index + 1, chosen, count);            /* without items[index] */
    chosen[count] = items[index];
    subsets(items, n, index + 1, chosen, count + 1);        /* with items[index] */
}

int main(void)
{
    place(0);
    printf("Total solutions: %d\n\n", solutions);

    int items[] = {1, 2, 3}, chosen[3];
    printf("Subsets of {1, 2, 3}: ");
    subsets(items, 3, 0, chosen, 0);
    printf("\n");
    return 0;
}
