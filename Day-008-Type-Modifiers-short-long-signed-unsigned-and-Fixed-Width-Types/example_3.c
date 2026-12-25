/* Day 008 · Type Modifiers: short, long, signed, unsigned and Fixed-Width Types
 * Fixed-width types for embedded-style code
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

int main(void)
{
    uint8_t  adc_low  = 0xFF;          /* exactly 8 bits  */
    uint16_t adc_value = 4095;         /* 12-bit ADC result fits in 16 bits */
    int32_t  energy_wh = -1500;        /* signed 32 bits */
    uint64_t timestamp_ms = 1735689600000ULL;

    printf("uint8_t  : %" PRIu8 " (%zu byte)\n", adc_low, sizeof adc_low);
    printf("uint16_t : %" PRIu16 " (%zu bytes)\n", adc_value, sizeof adc_value);
    printf("int32_t  : %" PRId32 " (%zu bytes)\n", energy_wh, sizeof energy_wh);
    printf("uint64_t : %" PRIu64 " (%zu bytes)\n", timestamp_ms, sizeof timestamp_ms);

    double voltage = adc_value * 3.3 / 4095;   /* convert ADC reading to volts */
    printf("ADC %u -> %.3f V\n", (unsigned)adc_value, voltage);
    return 0;
}
