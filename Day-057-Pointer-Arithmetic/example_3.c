/* Day 057 · Pointer Arithmetic
 * Sum, max and search using only pointers
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

int sum(const int *begin, const int *end)
{
    int s = 0;
    while (begin < end)
        s += *begin++;
    return s;
}

const int *find_max(const int *p, int n)
{
    const int *best = p;
    for (const int *q = p + 1; q < p + n; q++)
        if (*q > *best) best = q;
    return best;
}

int main(void)
{
    int load[] = {42, 38, 55, 61, 47, 29};
    int n = 6;
    printf("sum = %d\n", sum(load, load + n));
    const int *m = find_max(load, n);
    printf("max = %d at index %td\n", *m, m - load);   /* pointer difference = index */
    return 0;
}
