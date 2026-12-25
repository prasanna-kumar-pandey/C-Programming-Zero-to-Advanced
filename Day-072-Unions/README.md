# Day 072 · Unions

_Structures, Unions and Enums_

## A union: members share the same memory
```c
union Value {
    int i;
    float f;
    char text[8];
};
```
- All members start at the **same address**; the size of the union is the size of its **largest** member (plus padding).
- Only **one member holds a meaningful value at a time**: writing `f` overwrites `i`.

## struct vs. union
| | struct | union |
|---|---|---|
| Memory | sum of members (+ padding) | largest member |
| Members valid at once | all | one |
| Use | records | saving memory, viewing the same bytes in different ways, variant types |

## Uses
1. **Tagged union (variant)**: a struct with a `type` field and a union of possible values — e.g. a configuration value that can be int, double or string; a message that can be one of several kinds.
2. **Looking at the bytes** of a value (type punning): a float as its 4 bytes, a 32-bit register as 4 separate bytes. In C reading another member is allowed (it reinterprets the bytes). Check endianness!
3. **Memory saving** in embedded systems.

## Examples

### Example 1: Size of a union and shared memory  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

union Data {
    int i;
    double d;
    char s[12];
};

struct DataStruct {
    int i;
    double d;
    char s[12];
};

int main(void)
{
    union Data u;
    printf("sizeof union = %zu, sizeof struct = %zu\n", sizeof(union Data), sizeof(struct DataStruct));
    printf("addresses: &u.i = %p, &u.d = %p, &u.s = %p (all the same)\n",
           (void *)&u.i, (void *)&u.d, (void *)&u.s);

    u.i = 65;
    printf("after u.i = 65: u.i = %d\n", u.i);
    u.d = 2.5;                       /* overwrites the bytes of i */
    printf("after u.d = 2.5: u.d = %.1f (u.i is no longer meaningful)\n", u.d);
    return 0;
}
```

### Example 2: A tagged union: values of different types in one array  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

typedef enum { T_INT, T_DOUBLE, T_TEXT } Type;

typedef struct {
    const char *name;
    Type type;                  /* the "tag" says which member is valid */
    union {
        int i;
        double d;
        const char *text;
    } value;
} Setting;

void print_setting(const Setting *s)
{
    printf("%-14s = ", s->name);
    switch (s->type) {
    case T_INT:    printf("%d\n", s->value.i); break;
    case T_DOUBLE: printf("%.3f\n", s->value.d); break;
    case T_TEXT:   printf("\"%s\"\n", s->value.text); break;
    }
}

int main(void)
{
    Setting cfg[] = {
        {"baud_rate", T_INT, {.i = 9600}},
        {"ct_ratio", T_DOUBLE, {.d = 200.0 / 5}},
        {"meter_name", T_TEXT, {.text = "EM-Hostel-2"}},
        {"sample_ms", T_INT, {.i = 500}},
    };
    for (int k = 0; k < 4; k++) print_setting(&cfg[k]);
    printf("each setting takes %zu bytes\n", sizeof(Setting));
    return 0;
}
```

### Example 3: Looking at the bytes of a value and checking endianness  ([`example_3.c`](example_3.c))

```c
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
```

## Practice

1. Make a union that holds either a roll number (int) or an employee code (string) and a tag to tell which.
2. Print the 8 bytes of a `double` using a union.
3. Use a union to swap the two halves (16-bit words) of a 32-bit number.
4. Why can't a union safely hold two members' values at the same time?

---

[⬅ Day 071](../Day-071-typedef-Creating-Type-Aliases/README.md) · [🏠 Home](../README.md) · [Day 073 ➡](../Day-073-Enumerations-enum/README.md)
