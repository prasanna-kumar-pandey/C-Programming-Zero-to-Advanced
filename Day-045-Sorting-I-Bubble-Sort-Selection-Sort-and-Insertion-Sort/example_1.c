/* Day 045 · Sorting I: Bubble Sort, Selection Sort and Insertion Sort
 * Bubble sort with early exit and passes shown
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

void print(const int a[], int n)
{
    for (int i = 0; i < n; i++) printf("%3d", a[i]);
    printf("\n");
}

void bubble_sort(int a[], int n)
{
    for (int pass = 0; pass < n - 1; pass++) {
        int swapped = 0;
        for (int j = 0; j < n - 1 - pass; j++) {     /* the last 'pass' elements are already in place */
            if (a[j] > a[j + 1]) {
                int t = a[j]; a[j] = a[j + 1]; a[j + 1] = t;
                swapped = 1;
            }
        }
        printf("after pass %d:", pass + 1);
        print(a, n);
        if (!swapped) break;                          /* already sorted: stop early */
    }
}

int main(void)
{
    int a[] = {29, 10, 14, 37, 13, 5};
    int n = sizeof a / sizeof a[0];
    printf("original    :"); print(a, n);
    bubble_sort(a, n);
    return 0;
}
