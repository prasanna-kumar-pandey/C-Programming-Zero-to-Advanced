/* Day 018 · Type Conversion and Type Casting
 * The signed/unsigned comparison trap
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

int main(void)
{
    int a = -1;
    unsigned int b = 1;

    /* a is converted to unsigned: -1 becomes 4294967295, which is > 1 */
    if ((long long)a < (long long)b)          /* correct: compare as signed 64-bit numbers */
        printf("Correct comparison: -1 < 1\n");
    printf("(unsigned)-1 = %u\n", (unsigned)a);

    /* The same trap with sizeof (unsigned) */
    int n = -5;
    if (n < (int)sizeof(int))
        printf("With a cast: %d < sizeof(int)\n", n);
    return 0;
}
