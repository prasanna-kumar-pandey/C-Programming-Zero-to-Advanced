/* Day 065 · calloc, realloc and Growing Arrays
 * A growing array: read numbers until the end of input
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
// Input: 230 231 229 232 228 230 233 229 231 230 227 234
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int size = 0, capacity = 2;
    double *data = malloc(capacity * sizeof *data);
    if (!data) return 1;

    double value;
    while (scanf("%lf", &value) == 1) {
        if (size == capacity) {                       /* full: double the capacity */
            capacity *= 2;
            double *tmp = realloc(data, capacity * sizeof *data);
            if (!tmp) { free(data); return 1; }
            data = tmp;
            printf("grew to capacity %d\n", capacity);
        }
        data[size++] = value;
    }

    double sum = 0;
    for (int i = 0; i < size; i++) sum += data[i];
    printf("%d values read, average %.2f\n", size, sum / size);
    free(data);
    return 0;
}
