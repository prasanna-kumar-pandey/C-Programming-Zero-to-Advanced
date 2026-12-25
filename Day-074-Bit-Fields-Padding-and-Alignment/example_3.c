/* Day 074 · Bit Fields, Padding and Alignment
 * A packed structure for a data frame
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <stdint.h>

struct Frame {                    /* normal layout */
    uint8_t  start;
    uint16_t meter_id;
    uint32_t energy_wh;
    uint8_t  checksum;
};

struct __attribute__((packed)) PackedFrame {   /* GCC/Clang: no padding (exactly 8 bytes) */
    uint8_t  start;
    uint16_t meter_id;
    uint32_t energy_wh;
    uint8_t  checksum;
};

int main(void)
{
    printf("normal frame: %zu bytes, packed frame: %zu bytes\n", sizeof(struct Frame), sizeof(struct PackedFrame));

    struct PackedFrame f = {0x7E, 1203, 456789, 0};
    uint8_t sum = 0;
    const uint8_t *bytes = (const uint8_t *)&f;
    for (size_t i = 0; i < sizeof f - 1; i++) sum += bytes[i];
    f.checksum = (uint8_t)~sum;
    printf("frame bytes:");
    for (size_t i = 0; i < sizeof f; i++) printf(" %02X", ((const uint8_t *)&f)[i]);
    printf("\n");
    return 0;
}
