# Day 088 · Advanced Bit Manipulation for Embedded Systems

_Preprocessor and Advanced C_

## Bits are everywhere in embedded C
Microcontroller registers, communication protocols, sensor data, flags and checksums are all handled with bit operations.

## Masks and fields
```c
#define BIT(n)            (1u << (n))
#define SET_BIT(r, n)     ((r) |= BIT(n))
#define CLEAR_BIT(r, n)   ((r) &= ~BIT(n))
#define TOGGLE_BIT(r, n)  ((r) ^= BIT(n))
#define READ_BIT(r, n)    (((r) >> (n)) & 1u)
// a field of 'width' bits starting at bit 'pos'
#define FIELD_MASK(pos, width)  (((1u << (width)) - 1u) << (pos))
#define GET_FIELD(r, pos, width) (((r) >> (pos)) & ((1u << (width)) - 1u))
```

## Useful tricks
| Task | Code |
|------|------|
| lowest set bit | `x & -x` (or `x & (~x + 1)`) |
| clear lowest set bit | `x & (x - 1)` |
| count set bits | loop with `x &= x - 1`, or `__builtin_popcount(x)` |
| reverse bytes (endianness) | shifts and masks, or `__builtin_bswap32` |
| Gray code | `g = b ^ (b >> 1)` |
| parity | XOR of all bits |
| rotate left | `(x << n) | (x >> (32 - n))` (n between 1 and 31) |

## Checksums and CRC
Data sent over UART/RS-485/Modbus is protected by a **checksum** (sum or XOR of bytes) or a **CRC** (cyclic redundancy check), computed with shifts and XOR. Modbus RTU uses CRC-16 with polynomial 0xA001.

## Examples

### Example 1: Register macros: GPIO and a configuration register  ([`example_1.c`](example_1.c))

```c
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
```

### Example 2: Bit tricks: popcount, lowest bit, Gray code, rotate and byte swap  ([`example_2.c`](example_2.c))

```c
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
```

### Example 3: Checksums: XOR, sum and Modbus CRC-16  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <stdint.h>

uint8_t xor_checksum(const uint8_t *d, int n) { uint8_t c = 0; for (int i = 0; i < n; i++) c ^= d[i]; return c; }
uint8_t sum_checksum(const uint8_t *d, int n) { uint8_t c = 0; for (int i = 0; i < n; i++) c += d[i]; return (uint8_t)~c; }

uint16_t crc16_modbus(const uint8_t *d, int n)
{
    uint16_t crc = 0xFFFF;
    for (int i = 0; i < n; i++) {
        crc ^= d[i];
        for (int b = 0; b < 8; b++)
            crc = (crc & 1) ? (crc >> 1) ^ 0xA001 : crc >> 1;
    }
    return crc;
}

int main(void)
{
    /* Modbus request: slave 1, function 3 (read holding registers), start 0, count 10 */
    uint8_t frame[] = {0x01, 0x03, 0x00, 0x00, 0x00, 0x0A};
    int n = sizeof frame;
    uint16_t crc = crc16_modbus(frame, n);
    printf("frame:");
    for (int i = 0; i < n; i++) printf(" %02X", frame[i]);
    printf("\nCRC-16/Modbus = 0x%04X -> sent as %02X %02X (low byte first)\n", crc, crc & 0xFF, crc >> 8);
    printf("XOR checksum = 0x%02X, sum checksum = 0x%02X\n", xor_checksum(frame, n), sum_checksum(frame, n));

    frame[5] ^= 0x04;                      /* a single bit error during transmission */
    printf("after a 1-bit error the CRC becomes 0x%04X: error detected\n", crc16_modbus(frame, n));
    return 0;
}
```

## Practice

1. Pack red (5 bits), green (6 bits) and blue (5 bits) into a 16-bit RGB565 value and unpack it.
2. Check whether a number has alternating bits (like 1010101).
3. Find the position of the highest set bit of a 32-bit number.
4. Compute the parity bit of a byte for serial communication.

---

[⬅ Day 087](../Day-087-Date-and-Time-time-h/README.md) · [🏠 Home](../README.md) · [Day 089 ➡](../Day-089-Type-Qualifiers-and-inline-const-volatile-restrict/README.md)
