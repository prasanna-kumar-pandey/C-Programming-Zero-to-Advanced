/* Day 045 · Sorting I: Bubble Sort, Selection Sort and Insertion Sort
 * Selection sort and insertion sort
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

void print(const char *label, const int a[], int n)
{
    printf("%-10s:", label);
    for (int i = 0; i < n; i++) printf("%4d", a[i]);
    printf("\n");
}

void selection_sort(int a[], int n)
{
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++)
            if (a[j] < a[min]) min = j;
        if (min != i) { int t = a[i]; a[i] = a[min]; a[min] = t; }
    }
}

void insertion_sort(int a[], int n)
{
    for (int i = 1; i < n; i++) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key) {      /* shift bigger elements right */
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;                     /* drop the key into the gap */
    }
}

int main(void)
{
    int a[] = {64, 25, 12, 22, 11, 90, 3};
    int b[] = {64, 25, 12, 22, 11, 90, 3};
    int n = 7;
    print("input", a, n);
    selection_sort(a, n);
    print("selection", a, n);
    insertion_sort(b, n);
    print("insertion", b, n);
    return 0;
}
