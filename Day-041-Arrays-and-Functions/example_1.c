/* Day 041 · Arrays and Functions
 * Functions that read an array (const) and change an array
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

double average(const int a[], int n)
{
    long sum = 0;
    for (int i = 0; i < n; i++)
        sum += a[i];
    return n > 0 ? (double)sum / n : 0;
}

int index_of_max(const int a[], int n)
{
    int best = 0;
    for (int i = 1; i < n; i++)
        if (a[i] > a[best]) best = i;
    return best;
}

void add_grace(int a[], int n, int grace)     /* changes the caller's array */
{
    for (int i = 0; i < n; i++)
        if (a[i] >= 35 && a[i] < 40)
            a[i] += grace;
}

void print(const char *label, const int a[], int n)
{
    printf("%s:", label);
    for (int i = 0; i < n; i++) printf(" %d", a[i]);
    printf("\n");
}

int main(void)
{
    int marks[] = {56, 38, 91, 37, 74, 22, 39};
    int n = sizeof marks / sizeof marks[0];

    print("marks", marks, n);
    printf("average = %.2f, topper index = %d\n", average(marks, n), index_of_max(marks, n));
    add_grace(marks, n, 3);
    print("after grace", marks, n);
    return 0;
}
