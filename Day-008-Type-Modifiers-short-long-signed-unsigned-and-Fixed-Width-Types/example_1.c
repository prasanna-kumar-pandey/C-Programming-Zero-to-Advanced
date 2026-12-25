/* Day 008 · Type Modifiers: short, long, signed, unsigned and Fixed-Width Types
 * Limits of the integer types on your system
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>
#include <limits.h>
#include <float.h>

int main(void)
{
    printf("Bits in a byte : %d\n", CHAR_BIT);
    printf("short          : %d to %d (%zu bytes)\n", SHRT_MIN, SHRT_MAX, sizeof(short));
    printf("int            : %d to %d (%zu bytes)\n", INT_MIN, INT_MAX, sizeof(int));
    printf("unsigned int   : 0 to %u\n", UINT_MAX);
    printf("long           : %ld to %ld (%zu bytes)\n", LONG_MIN, LONG_MAX, sizeof(long));
    printf("long long      : %lld to %lld\n", LLONG_MIN, LLONG_MAX);
    printf("unsigned long long max: %llu\n", ULLONG_MAX);
    printf("float max      : %e (precision %d digits)\n", FLT_MAX, FLT_DIG);
    printf("double max     : %e (precision %d digits)\n", DBL_MAX, DBL_DIG);
    printf("long double    : %zu bytes\n", sizeof(long double));
    return 0;
}
