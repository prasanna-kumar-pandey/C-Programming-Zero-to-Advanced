/* Day 094 · Debugging with gdb and Printf Debugging
 * printf debugging with a DEBUG macro that prints to stderr
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

#ifdef NDEBUG
#define DEBUG(...) ((void)0)
#else
#define DEBUG(...) (fprintf(stderr, "%s:%d %s(): ", __FILE__, __LINE__, __func__), fprintf(stderr, __VA_ARGS__))
#endif

int binary_search(const int *a, int n, int key)
{
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        DEBUG("lo=%d hi=%d mid=%d a[mid]=%d\n", lo, hi, mid, a[mid]);
        if (a[mid] == key) return mid;
        if (a[mid] < key) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}

int main(void)
{
    int a[] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    printf("index of 23: %d\n", binary_search(a, 10, 23));
    return 0;
}
