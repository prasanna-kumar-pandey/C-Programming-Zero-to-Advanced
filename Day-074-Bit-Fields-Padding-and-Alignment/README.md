# Day 074 · Bit Fields, Padding and Alignment

_Structures, Unions and Enums_

## Padding and alignment
CPUs read data fastest when an `int` (4 bytes) starts at an address divisible by 4, a `double` by 8, etc. So the compiler inserts **padding bytes** between struct members and at the end:
```c
struct A { char c; int i; char d; };   // 1 + 3 pad + 4 + 1 + 3 pad = 12 bytes
struct B { int i; char c; char d; };   // 4 + 1 + 1 + 2 pad = 8 bytes
```
**Ordering members from largest to smallest** reduces padding. `offsetof(struct A, i)` (stddef.h) shows where a member starts; `_Alignof(type)` shows the required alignment (C11).

Packing (`__attribute__((packed))` in GCC, `#pragma pack(1)`) removes padding — used for file formats and network packets — but access can be slower or even fault on some CPUs.

## Bit fields
Members that occupy a given number of **bits**:
```c
struct Status {
    unsigned int power_on : 1;     // 1 bit
    unsigned int mode     : 3;     // 3 bits: 0..7
    unsigned int error    : 4;     // 4 bits: 0..15
};
```
- Save memory (many flags in one int); model hardware registers and protocol headers.
- You cannot take the address (`&`) of a bit field, and their exact layout (bit order) is **implementation-defined**: for portable register access, embedded programmers often prefer masks and shifts.
- Use `unsigned int` (or `_Bool`) as the type.

## Examples

### Example 1: Padding: same members, different order, different size  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <stddef.h>

struct Bad  { char c;  double d; char e; int i; };
struct Good { double d; int i; char c; char e; };

int main(void)
{
    printf("struct Bad : size %zu\n", sizeof(struct Bad));
    printf("   c at %zu, d at %zu, e at %zu, i at %zu\n",
           offsetof(struct Bad, c), offsetof(struct Bad, d), offsetof(struct Bad, e), offsetof(struct Bad, i));
    printf("struct Good: size %zu\n", sizeof(struct Good));
    printf("   d at %zu, i at %zu, c at %zu, e at %zu\n",
           offsetof(struct Good, d), offsetof(struct Good, i), offsetof(struct Good, c), offsetof(struct Good, e));
    printf("alignment: char %zu, int %zu, double %zu\n", _Alignof(char), _Alignof(int), _Alignof(double));
    printf("An array of 1000 Bad structs wastes %zu bytes compared to Good\n",
           1000 * (sizeof(struct Bad) - sizeof(struct Good)));
    return 0;
}
```

### Example 2: Bit fields for a status register  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

struct MotorStatus {
    unsigned int running   : 1;
    unsigned int direction : 1;   /* 0 = forward, 1 = reverse */
    unsigned int speed     : 3;   /* speed level 0..7 */
    unsigned int fault     : 3;   /* fault code 0..7 */
};

void show(struct MotorStatus m)
{
    printf("running=%u direction=%s speed=%u fault=%u\n",
           m.running, m.direction ? "reverse" : "forward", m.speed, m.fault);
}

int main(void)
{
    struct MotorStatus m = {0};
    printf("sizeof(struct MotorStatus) = %zu bytes for 8 bits of data\n", sizeof m);
    show(m);
    m.running = 1;
    m.speed = 5;
    show(m);
    m.speed = 9;          /* too big for 3 bits: only the low 3 bits (1) are kept.
                             WARNING EXPECTED: gcc warns "changes value from 9 to 1" */
    m.direction = 1;
    show(m);
    return 0;
}
```

### Example 3: A packed structure for a data frame  ([`example_3.c`](example_3.c))

```c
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
```

## Practice

1. Reorder the members of `struct { char a; double b; char c; int d; short e; }` to get the smallest size.
2. Make a bit-field struct for a date (day 5 bits, month 4 bits, year 7 bits since 2000) and print its size.
3. Do the same date packing with shifts and masks in a `uint16_t`.
4. What happens if you try `&m.speed` on a bit field?

---

[⬅ Day 073](../Day-073-Enumerations-enum/README.md) · [🏠 Home](../README.md) · [Day 075 ➡](../Day-075-Files-fopen-fclose-and-File-Modes/README.md)
