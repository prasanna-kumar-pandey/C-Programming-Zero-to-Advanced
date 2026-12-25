/* Day 086 · The Standard Library Toolbox: stdlib.h
 * Random numbers: dice, ranges, shuffling and Monte Carlo pi
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>
#include <stdlib.h>

int rand_between(int lo, int hi) { return lo + rand() % (hi - lo + 1); }
double rand01(void)              { return rand() / (RAND_MAX + 1.0); }

int main(void)
{
    srand(42);                                  /* fixed seed: repeatable; use srand(time(NULL)) for real use */

    int count[7] = {0};
    for (int i = 0; i < 60000; i++) count[rand_between(1, 6)]++;
    printf("60000 dice rolls:");
    for (int f = 1; f <= 6; f++) printf(" %d:%d", f, count[f]);
    printf("\n");

    int deck[10];
    for (int i = 0; i < 10; i++) deck[i] = i + 1;
    for (int i = 9; i > 0; i--) {               /* Fisher-Yates shuffle */
        int j = rand() % (i + 1);
        int t = deck[i]; deck[i] = deck[j]; deck[j] = t;
    }
    printf("shuffled:");
    for (int i = 0; i < 10; i++) printf(" %d", deck[i]);

    int inside = 0, n = 1000000;
    for (int i = 0; i < n; i++) {
        double x = rand01(), y = rand01();
        if (x * x + y * y < 1) inside++;
    }
    printf("\nMonte Carlo estimate of pi with %d points: %.4f\n", n, 4.0 * inside / n);
    return 0;
}
