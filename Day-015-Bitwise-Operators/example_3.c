/* Day 015 · Bitwise Operators
 * Useful bit tricks
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

int main(void)
{
    unsigned int nums[] = {1, 6, 8, 12, 64, 100};
    for (int i = 0; i < 6; i++) {
        unsigned int x = nums[i];
        int ones = 0;
        for (unsigned int t = x; t; t >>= 1)    /* count the 1 bits */
            ones += t & 1;
        printf("%3u: %s, power of 2: %s, set bits: %d, x*8 = %u, x/4 = %u\n",
               x, (x & 1) ? "odd " : "even",
               (x && !(x & (x - 1))) ? "yes" : "no ",
               ones, x << 3, x >> 2);
    }

    /* XOR finds the number that appears once when every other number appears twice */
    int arr[] = {4, 7, 2, 7, 4};
    int single = 0;
    for (int i = 0; i < 5; i++)
        single ^= arr[i];
    printf("The number that appears once: %d\n", single);
    return 0;
}
