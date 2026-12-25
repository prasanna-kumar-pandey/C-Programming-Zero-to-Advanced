/* Day 064 · Dynamic Memory: malloc and free
 * An array whose size is chosen at run time
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
// Input: 5
// Input: 12.5 18.2 9.7 22.1 15.0
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n;
    printf("How many readings? ");
    if (scanf("%d", &n) != 1 || n <= 0) return 1;

    double *r = malloc(n * sizeof *r);
    if (r == NULL) {
        printf("Out of memory\n");
        return 1;
    }

    printf("Enter %d readings: ", n);
    for (int i = 0; i < n; i++)
        scanf("%lf", &r[i]);              /* use it like an array */

    double sum = 0, max = r[0];
    for (int i = 0; i < n; i++) {
        sum += r[i];
        if (r[i] > max) max = r[i];
    }
    printf("\naverage %.2f, maximum %.2f\n", sum / n, max);

    free(r);                              /* give the memory back */
    r = NULL;
    return 0;
}
