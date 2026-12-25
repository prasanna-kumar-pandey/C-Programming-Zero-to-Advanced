# Day 090 · Modern C: C99, C11 and C23 Features

_Preprocessor and Advanced C_

## C99 highlights
- `//` comments, declarations anywhere and in `for`
- `bool` (`<stdbool.h>`), `long long`, fixed-width `<stdint.h>`
- **designated initializers**: `struct P p = {.y = 2, .x = 1}; int a[10] = {[3] = 7};`
- **compound literals**: `draw((struct Point){3, 4});`, `sum((int[]){1, 2, 3}, 3)`
- variable-length arrays, `inline`, `restrict`, `snprintf`, `<complex.h>`, `__func__`, variadic macros
- **flexible array member**: `struct Msg { int len; char data[]; };` (allocate header + data in one malloc)

## C11 highlights
- `_Static_assert(expr, "msg")` — compile-time checks
- `_Generic` — choose an expression by type (type-generic macros)
- `_Alignas`, `_Alignof`, `_Noreturn`, anonymous structs/unions
- `<threads.h>` (optional), `<stdatomic.h>`, `timespec_get`, `aligned_alloc`, `"x"` exclusive fopen mode

## C23 highlights
`true`/`false`/`bool` as keywords, `nullptr`, `typeof`, `auto` type inference, `constexpr`, binary literals `0b1010` and digit separators `1'000'000`, `[[nodiscard]]`, `[[maybe_unused]]` attributes, `#embed`, `<stdbit.h>`. Compile with `-std=c2x` / `-std=c23` on recent GCC/Clang.

## Examples

### Example 1: Designated initializers and compound literals  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

typedef struct { double x, y; } Point;
typedef struct { const char *name; int pins; double voltage; } Chip;

double area(Point a, Point b, Point c)
{
    double v = (a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y)) / 2;
    return v < 0 ? -v : v;
}

int sum(const int *a, int n) { int s = 0; for (int i = 0; i < n; i++) s += a[i]; return s; }

int main(void)
{
    Chip mcu = {.voltage = 3.3, .name = "STM32F103", .pins = 48};
    printf("%s: %d pins, %.1f V\n", mcu.name, mcu.pins, mcu.voltage);

    int lookup[8] = {[0] = 1, [3] = 9, [7] = 4};
    printf("lookup:");
    for (int i = 0; i < 8; i++) printf(" %d", lookup[i]);
    printf("\n");

    /* compound literals: unnamed temporary structs and arrays */
    printf("triangle area = %.1f\n", area((Point){0, 0}, (Point){4, 0}, (Point){0, 3}));
    printf("sum = %d\n", sum((int[]){5, 10, 15, 20}, 4));
    return 0;
}
```

### Example 2: _Static_assert, _Generic and a flexible array member  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

_Static_assert(sizeof(uint32_t) == 4, "uint32_t must be 4 bytes");

#define TYPE_NAME(x) _Generic((x), \
    int: "int", double: "double", float: "float", char *: "char *", default: "other")

#define ABS(x) _Generic((x), int: abs_i, double: abs_d)(x)
static int abs_i(int v) { return v < 0 ? -v : v; }
static double abs_d(double v) { return v < 0 ? -v : v; }

typedef struct {
    int length;
    char text[];            /* flexible array member: must be last */
} Message;

Message *message_new(const char *s)
{
    int len = (int)strlen(s);
    Message *m = malloc(sizeof *m + len + 1);    /* header and text in one block */
    if (!m) return NULL;
    m->length = len;
    memcpy(m->text, s, len + 1);
    return m;
}

int main(void)
{
    int i = 3; double d = 2.5; float f = 1.0f; char *s = "hi";
    printf("%s %s %s %s\n", TYPE_NAME(i), TYPE_NAME(d), TYPE_NAME(f), TYPE_NAME(s));
    printf("ABS(-7) = %d, ABS(-2.25) = %.2f\n", ABS(-7), ABS(-2.25));

    Message *m = message_new("Breaker CB-2 closed");
    if (m) {
        printf("message of %d chars: %s (struct header only %zu bytes)\n", m->length, m->text, sizeof(Message));
        free(m);
    }
    return 0;
}
```

### Example 3: complex numbers with complex.h  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <complex.h>
#include <math.h>

int main(void)
{
    const double PI = acos(-1.0);
    double f = 50, R = 10, L = 0.05, C = 200e-6;
    double w = 2 * PI * f;

    double complex ZR = R;
    double complex ZL = I * w * L;              /* I is the imaginary unit from complex.h */
    double complex ZC = 1.0 / (I * w * C);
    double complex Z = ZR + ZL + ZC;            /* series RLC */
    double complex V = 230;
    double complex current = V / Z;

    printf("ZL = %.3fj, ZC = %.3fj ohm\n", cimag(ZL), cimag(ZC));
    printf("Z  = %.3f %+.3fj ohm, |Z| = %.3f ohm\n", creal(Z), cimag(Z), cabs(Z));
    printf("I  = %.3f A at %.2f degrees\n", cabs(current), carg(current) * 180 / PI);
    printf("resonant frequency = %.2f Hz\n", 1 / (2 * PI * sqrt(L * C)));
    return 0;
}
```

## Practice

1. Use designated initializers to create an array of 12 month lengths where only February is named explicitly.
2. Write a `_Generic` macro `PRINT(x)` that prints ints with %d, doubles with %f and strings with %s.
3. Use `_Static_assert` to check that a struct used in a file format is exactly 16 bytes.
4. Compute the impedance of a parallel RLC circuit with `complex.h`.

---

[⬅ Day 089](../Day-089-Type-Qualifiers-and-inline-const-volatile-restrict/README.md) · [🏠 Home](../README.md) · [Day 091 ➡](../Day-091-Undefined-Behaviour-and-Common-C-Mistakes/README.md)
