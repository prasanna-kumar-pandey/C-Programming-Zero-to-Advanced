/* Day 040 · Array Operations: Traverse, Max, Min, Reverse, Insert and Delete
 * Reverse, insert and delete
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

void print(const int a[], int n)
{
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("(n = %d)\n", n);
}

int main(void)
{
    int a[20] = {10, 20, 30, 40, 50};      /* capacity 20, 5 used */
    int n = 5;
    print(a, n);

    for (int i = 0; i < n / 2; i++) {      /* reverse in place */
        int t = a[i];
        a[i] = a[n - 1 - i];
        a[n - 1 - i] = t;
    }
    printf("reversed : "); print(a, n);

    int pos = 2, value = 99;               /* insert 99 at index 2 */
    for (int i = n; i > pos; i--)
        a[i] = a[i - 1];                   /* shift right, starting from the end */
    a[pos] = value;
    n++;
    printf("inserted : "); print(a, n);

    pos = 0;                               /* delete index 0 */
    for (int i = pos; i < n - 1; i++)
        a[i] = a[i + 1];                   /* shift left */
    n--;
    printf("deleted  : "); print(a, n);
    return 0;
}
