/* Day 058 · Pointers and Arrays
 * Pointer versions of array algorithms
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

void print(const int *p, int n)
{
    for (const int *end = p + n; p < end; p++)
        printf("%d ", *p);
    printf("\n");
}

void bubble_sort(int *a, int n)
{
    for (int *last = a + n - 1; last > a; last--)
        for (int *q = a; q < last; q++)
            if (*q > *(q + 1)) {
                int t = *q; *q = *(q + 1); *(q + 1) = t;
            }
}

int main(void)
{
    int marks[] = {72, 45, 91, 60, 83, 55};
    int n = sizeof marks / sizeof marks[0];
    print(marks, n);
    bubble_sort(marks, n);
    print(marks, n);
    print(marks + 2, 3);                 /* part of an array: elements 2..4 */
    return 0;
}
