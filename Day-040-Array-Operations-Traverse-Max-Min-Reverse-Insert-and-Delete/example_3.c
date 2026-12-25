/* Day 040 · Array Operations: Traverse, Max, Min, Reverse, Insert and Delete
 * Copy, compare, and count even/odd/positive/negative
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <string.h>

int main(void)
{
    int src[8] = {4, -7, 0, 12, -3, 9, 8, -1};
    int copy[8];

    for (int i = 0; i < 8; i++)            /* copy with a loop ... */
        copy[i] = src[i];
    int copy2[8];
    memcpy(copy2, src, sizeof src);        /* ... or with memcpy */

    int same = 1;
    for (int i = 0; i < 8; i++)
        if (copy[i] != src[i]) { same = 0; break; }
    printf("copies equal: %d, memcmp says: %d\n", same, memcmp(copy2, src, sizeof src) == 0);

    int even = 0, odd = 0, pos = 0, neg = 0, zero = 0;
    for (int i = 0; i < 8; i++) {
        if (src[i] % 2 == 0) even++; else odd++;
        if (src[i] > 0) pos++; else if (src[i] < 0) neg++; else zero++;
    }
    printf("even %d, odd %d, positive %d, negative %d, zero %d\n", even, odd, pos, neg, zero);
    return 0;
}
