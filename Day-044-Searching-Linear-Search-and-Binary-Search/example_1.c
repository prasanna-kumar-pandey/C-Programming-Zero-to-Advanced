/* Day 044 · Searching: Linear Search and Binary Search
 * Linear search: all occurrences and the count of comparisons
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

int linear_search(const int a[], int n, int key, int *comparisons)
{
    *comparisons = 0;
    for (int i = 0; i < n; i++) {
        (*comparisons)++;
        if (a[i] == key) return i;
    }
    return -1;
}

int main(void)
{
    int roll[] = {41, 17, 63, 8, 29, 63, 55, 12};
    int n = sizeof roll / sizeof roll[0];
    int keys[] = {29, 63, 100};

    for (int k = 0; k < 3; k++) {
        int comps;
        int pos = linear_search(roll, n, keys[k], &comps);
        if (pos >= 0) printf("%d found at index %d after %d comparisons\n", keys[k], pos, comps);
        else          printf("%d not found (%d comparisons)\n", keys[k], comps);
    }

    printf("All positions of 63:");
    for (int i = 0; i < n; i++)
        if (roll[i] == 63) printf(" %d", i);
    printf("\n");
    return 0;
}
