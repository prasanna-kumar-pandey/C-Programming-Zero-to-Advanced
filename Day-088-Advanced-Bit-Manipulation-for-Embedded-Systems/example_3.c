/* Day 088 · Advanced Bit Manipulation for Embedded Systems
 * Checksums: XOR, sum and Modbus CRC-16
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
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
