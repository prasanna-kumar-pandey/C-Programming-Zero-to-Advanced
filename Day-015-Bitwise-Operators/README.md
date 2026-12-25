# Day 015 · Bitwise Operators

_Basics_

## Working on individual bits
| Operator | Name | Rule (per bit) | 12 op 10 (1100, 1010) |
|----------|------|----------------|------------------------|
| `&` | AND | 1 if both 1 | 8 (1000) |
| `|` | OR | 1 if any 1 | 14 (1110) |
| `^` | XOR | 1 if different | 6 (0110) |
| `~` | NOT | flips every bit | `~12` = −13 for int |
| `<<` | left shift | moves bits left, fills 0 | `12 << 1` = 24 (×2) |
| `>>` | right shift | moves bits right | `12 >> 2` = 3 (÷4) |

## Common bit tricks (used everywhere in embedded C)
| Task | Code |
|------|------|
| Set bit n | `x |= (1u << n)` |
| Clear bit n | `x &= ~(1u << n)` |
| Toggle bit n | `x ^= (1u << n)` |
| Check bit n | `(x >> n) & 1` or `x & (1u << n)` |
| Is x even? | `(x & 1) == 0` |
| Multiply / divide by 2ⁿ | `x << n`, `x >> n` |
| Is x a power of 2? | `x && !(x & (x - 1))` |

## Notes
- Use **unsigned** types for bit operations. Shifting negative numbers right is implementation-defined, and shifting into the sign bit is undefined.
- Shifting by more than the width of the type (e.g. `1 << 32` for a 32-bit int) is undefined.
- Don't confuse `&` with `&&` and `|` with `||`: `2 & 1` is 0 but `2 && 1` is 1.

## Examples

### Example 1: Bitwise operators with binary printing  ([`example_1.c`](example_1.c))

```c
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
```

### Example 2: Setting, clearing, toggling and checking bits (a relay control register)  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

#define RELAY_PUMP   0      /* bit numbers in the control register */
#define RELAY_FAN    1
#define RELAY_LIGHT  2
#define RELAY_HEATER 3

void show(unsigned char reg)
{
    printf("register = 0x%02X : pump=%d fan=%d light=%d heater=%d\n", reg,
           (reg >> RELAY_PUMP) & 1, (reg >> RELAY_FAN) & 1,
           (reg >> RELAY_LIGHT) & 1, (reg >> RELAY_HEATER) & 1);
}

int main(void)
{
    unsigned char control = 0;
    show(control);

    control |= (1u << RELAY_PUMP) | (1u << RELAY_LIGHT);   /* switch ON pump and light */
    show(control);

    control ^= (1u << RELAY_FAN);                           /* toggle fan */
    show(control);

    control &= (unsigned char)~(1u << RELAY_PUMP);          /* switch OFF pump */
    show(control);

    if (control & (1u << RELAY_LIGHT))
        printf("The light is ON\n");
    return 0;
}
```

### Example 3: Useful bit tricks  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

int main(void)
{
    unsigned int nums[] = {1, 6, 8, 12, 64, 100};
    for (int i = 0; i < 6; i++) {
        unsigned int x = nums[i];
        int ones = 0;
        for (unsigned int t = x; t; t >>= 1)    /* count the 1 bits */
            ones += t & 1;
        printf("%3u: %s, power of 2: %s, set bits: %d, x*8 = %u, x/4 = %u\n",
               x, (x & 1) ? "odd " : "even",
               (x && !(x & (x - 1))) ? "yes" : "no ",
               ones, x << 3, x >> 2);
    }

    /* XOR finds the number that appears once when every other number appears twice */
    int arr[] = {4, 7, 2, 7, 4};
    int single = 0;
    for (int i = 0; i < 5; i++)
        single ^= arr[i];
    printf("The number that appears once: %d\n", single);
    return 0;
}
```

## Practice

1. Print the binary form of any number from 0 to 255 entered by the user.
2. Write expressions to set bit 5, clear bit 0 and toggle bit 3 of a variable.
3. Check whether two integers have opposite signs using `^`.
4. Count how many bits must be flipped to convert 29 to 15.

---

[⬅ Day 014](../Day-014-Assignment-Increment-and-Decrement-Operators/README.md) · [🏠 Home](../README.md) · [Day 016 ➡](../Day-016-Conditional-Comma-sizeof-and-Other-Operators/README.md)
