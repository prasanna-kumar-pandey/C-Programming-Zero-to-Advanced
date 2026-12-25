/* Day 088 · Advanced Bit Manipulation for Embedded Systems
 * Register macros: GPIO and a configuration register
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>
#include <stdint.h>

#define BIT(n)                   (1u << (n))
#define SET_BIT(r, n)            ((r) |= BIT(n))
#define CLEAR_BIT(r, n)          ((r) &= ~BIT(n))
#define TOGGLE_BIT(r, n)         ((r) ^= BIT(n))
#define READ_BIT(r, n)           (((r) >> (n)) & 1u)
#define FIELD_MASK(pos, w)       ((((uint32_t)1 << (w)) - 1u) << (pos))
#define GET_FIELD(r, pos, w)     (((r) >> (pos)) & (((uint32_t)1 << (w)) - 1u))
#define SET_FIELD(r, pos, w, v)  ((r) = ((r) & ~FIELD_MASK(pos, w)) | (((uint32_t)(v) << (pos)) & FIELD_MASK(pos, w)))

void print_bin(uint32_t x, int bits)
{
    for (int i = bits - 1; i >= 0; i--) putchar(READ_BIT(x, i) ? '1' : '0');
}

int main(void)
{
    uint32_t gpio = 0;
    SET_BIT(gpio, 0);  SET_BIT(gpio, 5);  TOGGLE_BIT(gpio, 7);  CLEAR_BIT(gpio, 0);
    printf("GPIO register: "); print_bin(gpio, 8); printf("\n");

    /* ADC config register: bits 0-2 channel, bits 3-4 gain, bits 8-11 sample time */
    uint32_t adc = 0;
    SET_FIELD(adc, 0, 3, 5);       /* channel 5 */
    SET_FIELD(adc, 3, 2, 2);       /* gain code 2 */
    SET_FIELD(adc, 8, 4, 12);      /* sample time 12 */
    printf("ADC register : "); print_bin(adc, 12);
    printf("  -> channel %u, gain %u, sample time %u\n",
           (unsigned)GET_FIELD(adc, 0, 3), (unsigned)GET_FIELD(adc, 3, 2), (unsigned)GET_FIELD(adc, 8, 4));
    return 0;
}
