/* Day 091 · Undefined Behaviour and Common C Mistakes
 * The sanitizer catches signed overflow and a bad shift
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
// NOSAN NORUN  (run it yourself: gcc -fsanitize=undefined example_1.c -o example_1 && ./example_1)
// WARNING EXPECTED: gcc may warn about the overflow because it can see it at compile time.
#include <stdio.h>
#include <limits.h>

int main(void)
{
    int big = INT_MAX;
    int r = big + 1;                 /* UB: signed overflow. UBSan: "signed integer overflow" */
    printf("INT_MAX + 1 = %d\n", r);

    int n = 32;
    unsigned x = 1u << n;            /* UB: shift by the full width. UBSan: "shift exponent 32 is too large" */
    printf("1u << 32 = %u\n", x);

    int a[5] = {0};
    int i = 5;
    printf("a[5] = %d\n", a[i]);     /* UB: out of bounds. ASan: "stack-buffer-overflow" */
    return 0;
}
