/* Day 015 · Bitwise Operators
 * Bitwise operators with binary printing
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

void print_bits(const char *label, unsigned int x)
{
    printf("%-10s = %3u = ", label, x);
    for (int i = 7; i >= 0; i--)
        putchar((x >> i) & 1 ? '1' : '0');
    putchar('\n');
}

int main(void)
{
    unsigned int a = 12, b = 10;
    print_bits("a", a);
    print_bits("b", b);
    print_bits("a & b", a & b);
    print_bits("a | b", a | b);
    print_bits("a ^ b", a ^ b);
    print_bits("~a (8 bit)", ~a & 0xFF);
    print_bits("a << 2", a << 2);
    print_bits("a >> 2", a >> 2);
    return 0;
}
