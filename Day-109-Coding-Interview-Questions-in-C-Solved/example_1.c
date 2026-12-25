/* Day 109 · Coding Interview Questions in C (Solved)
 * my_atoi, endianness-free byte reversal, and power of two
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>
#include <limits.h>
#include <ctype.h>

int my_atoi(const char *s, int *ok)              /* with sign, spaces and overflow check */
{
    *ok = 0;
    while (isspace((unsigned char)*s)) s++;
    int sign = 1;
    if (*s == '+' || *s == '-') { if (*s == '-') sign = -1; s++; }
    if (!isdigit((unsigned char)*s)) return 0;
    long long v = 0;
    while (isdigit((unsigned char)*s)) {
        v = v * 10 + (*s++ - '0');
        if (sign * v > INT_MAX || sign * v < INT_MIN) return 0;
    }
    if (*s != '\0') return 0;
    *ok = 1;
    return (int)(sign * v);
}

unsigned reverse_bits(unsigned x)
{
    unsigned r = 0;
    for (int i = 0; i < 32; i++) { r = (r << 1) | (x & 1); x >>= 1; }
    return r;
}

int main(void)
{
    const char *tests[] = {"  -1234", "+56", "99999999999", "12x"};
    for (int i = 0; i < 4; i++) {
        int ok, v = my_atoi(tests[i], &ok);
        if (ok) printf("my_atoi(\"%s\") = %d\n", tests[i], v);
        else    printf("my_atoi(\"%s\") -> invalid\n", tests[i]);
    }
    printf("reverse_bits(1) = 0x%08X\n", reverse_bits(1));
    for (unsigned n = 0; n <= 16; n += 4)
        printf("%u is %sa power of two\n", n, (n && !(n & (n - 1))) ? "" : "not ");
    return 0;
}
