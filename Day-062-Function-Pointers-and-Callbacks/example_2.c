/* Day 062 · Function Pointers and Callbacks
 * Callbacks: apply, filter and qsort comparators
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void apply(double *x, int n, double (*f)(double))
{
    for (int i = 0; i < n; i++) x[i] = f(x[i]);
}

int count_if(const int *a, int n, int (*pred)(int))
{
    int c = 0;
    for (int i = 0; i < n; i++) if (pred(a[i])) c++;
    return c;
}

double to_kw(double w) { return w / 1000; }
int is_even(int v)     { return v % 2 == 0; }
int is_big(int v)      { return v > 50; }

int by_length(const void *a, const void *b)
{
    const char *x = *(const char *const *)a, *y = *(const char *const *)b;
    return (int)strlen(x) - (int)strlen(y);
}

int main(void)
{
    double power[] = {1500, 750, 2200};
    apply(power, 3, to_kw);
    printf("in kW: %.2f %.2f %.2f\n", power[0], power[1], power[2]);

    int nums[] = {12, 75, 33, 58, 90, 7};
    printf("even: %d, bigger than 50: %d\n", count_if(nums, 6, is_even), count_if(nums, 6, is_big));

    const char *words[] = {"transformer", "fuse", "relay", "busbar", "CT"};
    qsort(words, 5, sizeof words[0], by_length);
    printf("by length:");
    for (int i = 0; i < 5; i++) printf(" %s", words[i]);
    printf("\n");
    return 0;
}
