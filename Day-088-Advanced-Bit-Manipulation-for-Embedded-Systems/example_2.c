/* Day 088 · Advanced Bit Manipulation for Embedded Systems
 * Bit tricks: popcount, lowest bit, Gray code, rotate and byte swap
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>
#include <stdint.h>

int popcount(uint32_t x) { int n = 0; while (x) { x &= x - 1; n++; } return n; }
uint32_t rotl(uint32_t x, int n) { return (x << n) | (x >> (32 - n)); }
uint32_t bswap(uint32_t x)
{
    return (x >> 24) | ((x >> 8) & 0xFF00u) | ((x << 8) & 0xFF0000u) | (x << 24);
}

int main(void)
{
    uint32_t x = 0xB4;           /* 1011 0100 */
    printf("x = 0x%X: set bits %d (builtin %d), lowest set bit 0x%X, x with lowest cleared 0x%X\n",
           (unsigned)x, popcount(x), __builtin_popcount(x), (unsigned)(x & -x), (unsigned)(x & (x - 1)));

    printf("binary -> Gray code: ");
    for (unsigned b = 0; b < 8; b++) printf("%u->%u ", b, b ^ (b >> 1));
    printf("\n");

    printf("rotl(0x80000001, 1) = 0x%08X\n", (unsigned)rotl(0x80000001u, 1));
    printf("bswap(0x12345678)   = 0x%08X (builtin 0x%08X)\n", (unsigned)bswap(0x12345678u), (unsigned)__builtin_bswap32(0x12345678u));
    return 0;
}
