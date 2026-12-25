/* Day 072 · Unions
 * Looking at the bytes of a value and checking endianness
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <stdint.h>

union Word {
    uint32_t value;
    uint8_t bytes[4];
};

union FloatBits {
    float f;
    uint32_t bits;
};

int main(void)
{
    union Word w;
    w.value = 0x12345678;
    printf("0x%08X stored as bytes: %02X %02X %02X %02X -> %s-endian\n",
           (unsigned)w.value, w.bytes[0], w.bytes[1], w.bytes[2], w.bytes[3],
           w.bytes[0] == 0x78 ? "little" : "big");

    union FloatBits fb;
    fb.f = -6.25f;
    unsigned sign = fb.bits >> 31, exponent = (fb.bits >> 23) & 0xFF, mantissa = fb.bits & 0x7FFFFF;
    printf("%.2f as IEEE-754 bits: 0x%08X (sign %u, exponent %u -> 2^%d, mantissa 0x%06X)\n",
           fb.f, (unsigned)fb.bits, sign, exponent, (int)exponent - 127, mantissa);
    return 0;
}
