# Day 008 · Type Modifiers: short, long, signed, unsigned and Fixed-Width Types

_Basics_

## Modifiers change size or sign
| Type | Typical size (64-bit Linux) | Range | printf |
|------|------|-------|--------|
| `short` | 2 | −32,768 … 32,767 | `%hd` |
| `unsigned short` | 2 | 0 … 65,535 | `%hu` |
| `int` | 4 | −2,147,483,648 … 2,147,483,647 | `%d` |
| `unsigned int` | 4 | 0 … 4,294,967,295 | `%u` |
| `long` | 8 (4 on Windows!) | | `%ld` |
| `long long` | 8 | ±9.22 × 10¹⁸ | `%lld` |
| `unsigned long long` | 8 | 0 … 1.8 × 10¹⁹ | `%llu` |
| `signed char` / `unsigned char` | 1 | −128…127 / 0…255 | `%hhd` / `%hhu` |
| `long double` | 16 (varies) | more precision | `%Lf` |

## limits.h and float.h
`INT_MAX`, `INT_MIN`, `UINT_MAX`, `LLONG_MAX`, `CHAR_BIT` (bits per byte), `FLT_MAX`, `DBL_EPSILON` … give the exact limits on your system.

## stdint.h: types with a guaranteed size
`int8_t`, `uint8_t`, `int16_t`, `uint16_t`, `int32_t`, `uint32_t`, `int64_t`, `uint64_t`. These are used everywhere in **embedded systems** (registers have a fixed size). Print them portably with macros from `inttypes.h`: `printf("%" PRId32, x)`.

## Overflow
- **Unsigned** overflow is defined: it **wraps around** (`UINT_MAX + 1 == 0`).
- **Signed** overflow is **undefined behaviour**: the program may do anything. Use a bigger type or check before adding.
- `size_t` is the unsigned type used for sizes and indexes (`%zu`).

## Examples

### Example 1: Limits of the integer types on your system  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <limits.h>
#include <float.h>

int main(void)
{
    printf("Bits in a byte : %d\n", CHAR_BIT);
    printf("short          : %d to %d (%zu bytes)\n", SHRT_MIN, SHRT_MAX, sizeof(short));
    printf("int            : %d to %d (%zu bytes)\n", INT_MIN, INT_MAX, sizeof(int));
    printf("unsigned int   : 0 to %u\n", UINT_MAX);
    printf("long           : %ld to %ld (%zu bytes)\n", LONG_MIN, LONG_MAX, sizeof(long));
    printf("long long      : %lld to %lld\n", LLONG_MIN, LLONG_MAX);
    printf("unsigned long long max: %llu\n", ULLONG_MAX);
    printf("float max      : %e (precision %d digits)\n", FLT_MAX, FLT_DIG);
    printf("double max     : %e (precision %d digits)\n", DBL_MAX, DBL_DIG);
    printf("long double    : %zu bytes\n", sizeof(long double));
    return 0;
}
```

### Example 2: Unsigned wrap-around and avoiding signed overflow  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <limits.h>

int main(void)
{
    unsigned int u = UINT_MAX;
    printf("UINT_MAX     = %u\n", u);
    printf("UINT_MAX + 1 = %u  (wraps to 0)\n", u + 1u);

    unsigned char counter = 250;
    for (int i = 0; i < 10; i++)
        counter++;                     /* 250 + 10 = 260 -> 260 - 256 = 4 */
    printf("unsigned char 250 + 10 = %d\n", counter);

    int a = INT_MAX, b = 1;
    /* a + b would be signed overflow (undefined behaviour). Check first: */
    if (a > INT_MAX - b)
        printf("a + b would overflow an int; using long long: %lld\n", (long long)a + b);

    /* Factorial of 20 needs 64 bits */
    unsigned long long fact = 1;
    for (int i = 1; i <= 20; i++)
        fact *= i;
    printf("20! = %llu\n", fact);
    return 0;
}
```

### Example 3: Fixed-width types for embedded-style code  ([`example_3.c`](example_3.c))

```c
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
```

## Practice

1. Which type would you use for: population of India, temperature in a room, age, the number of bytes of a file, a 16-bit sensor register?
2. Print the size of `long` on your computer. Is it 4 or 8?
3. What is printed by `unsigned int x = 0; x--; printf("%u", x);`?
4. Compute 2⁶³ with `unsigned long long` and print it.

---

[⬅ Day 007](../Day-007-Data-Types-int-char-float-and-double/README.md) · [🏠 Home](../README.md) · [Day 009 ➡](../Day-009-Constants-and-Literals/README.md)
