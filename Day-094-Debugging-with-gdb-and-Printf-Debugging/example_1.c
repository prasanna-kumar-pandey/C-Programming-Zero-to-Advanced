/* Day 094 · Debugging with gdb and Printf Debugging
 * A buggy program to practise with gdb (the bugs are explained)
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
// Practise: gcc -g -O0 example_1.c -o example_1 && gdb ./example_1
//   (gdb) break average
//   (gdb) run
//   (gdb) next          ... repeat, and watch 'sum' and 'i' with: display sum   display i
//   (gdb) print values[i]
// This version is FIXED; the comments show the original bugs.
#include <stdio.h>

double average(const int *values, int n)
{
    int sum = 0;
    for (int i = 0; i < n; i++)          /* bug 1 was: i <= n  (reads past the end) */
        sum += values[i];
    return (double)sum / n;              /* bug 2 was: sum / n (integer division) */
}

int main(void)
{
    int marks[] = {78, 85, 92, 66};
    printf("average = %.2f\n", average(marks, 4));
    return 0;
}
