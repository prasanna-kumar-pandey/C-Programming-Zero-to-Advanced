# Day 082 · Preprocessor Macros: #define, Function-like Macros, # and ##

_Preprocessor and Advanced C_

## The preprocessor
Runs **before** compilation and works on **text**. Directives start with `#`: `#include`, `#define`, `#undef`, `#if`, `#ifdef`, `#ifndef`, `#elif`, `#else`, `#endif`, `#error`, `#warning`, `#pragma`, `#line`.

## Object-like and function-like macros
```c
#define BUFFER_SIZE 256
#define SQUARE(x) ((x) * (x))          // parenthesize every parameter AND the whole body
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#undef BUFFER_SIZE                     // remove a macro
```

## Pitfalls
| Problem | Example | Fix |
|---------|---------|-----|
| missing parentheses | `#define DOUBLE(x) x+x` → `3*DOUBLE(2)` = 8 | `((x)+(x))` |
| arguments evaluated twice | `MAX(i++, j)` increments i twice | use an `inline` function |
| no type checking | `SQUARE("abc")` | inline function |
| multi-statement macro in an if | `if (c) SWAP(a, b); else …` breaks | wrap in `do { … } while (0)` |

## Stringizing `#` and token pasting `##`
- `#x` turns the argument into a string literal: `#define SHOW(x) printf(#x " = %d\n", x)` → `SHOW(a+b)` prints `a+b = 7`.
- `a##b` glues tokens: `#define REG(n) reg_##n` → `REG(5)` becomes `reg_5`.

## Variadic macros (C99)
`#define LOG(fmt, ...) fprintf(stderr, "[log] " fmt "\n", __VA_ARGS__)`

## Macro or inline function?
Prefer `static inline` functions for computations (type-safe, arguments evaluated once, debuggable). Use macros for constants in `#if`, for `#`/`##` tricks, for code that must work with any type, and for logging with `__FILE__`/`__LINE__`.

## Examples

### Example 1: Function-like macros and their pitfalls  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

#define SQUARE_BAD(x) x * x
#define SQUARE(x) ((x) * (x))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

static inline int max_int(int a, int b) { return a > b ? a : b; }

int main(void)
{
    printf("SQUARE_BAD(2 + 3) = %d (2 + 3 * 2 + 3)\n", SQUARE_BAD(2 + 3));
    printf("SQUARE(2 + 3)     = %d\n", SQUARE(2 + 3));
    printf("MAX(4.5, 2)       = %.1f (works for any type)\n", MAX(4.5, 2));

    int i = 5, j = 3;
    int m = MAX(i++, j);          /* i++ is evaluated twice: once in the test, once in the result */
    printf("MAX(i++, j) = %d, and i is now %d (incremented twice!)\n", m, i);

    i = 5;
    m = max_int(i++, j);          /* a function evaluates each argument once */
    printf("max_int(i++, j) = %d, and i is now %d\n", m, i);
    return 0;
}
```

### Example 2: Stringizing, token pasting and do-while(0)  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

#define SHOW_INT(expr) printf(#expr " = %d\n", (expr))
#define SHOW_DBL(expr) printf(#expr " = %.4f\n", (expr))
#define MAKE_GETTER(name) int get_##name(void) { return name; }
#define SWAP(type, a, b) do { type tmp_ = (a); (a) = (b); (b) = tmp_; } while (0)

int voltage = 230, current = 12;
MAKE_GETTER(voltage)            /* creates int get_voltage(void) */
MAKE_GETTER(current)            /* creates int get_current(void) */

int main(void)
{
    int a = 7, b = 3;
    SHOW_INT(a + b);
    SHOW_INT(a * b - 1);
    SHOW_DBL(1.0 / 3);
    printf("get_voltage() = %d, get_current() = %d\n", get_voltage(), get_current());

    if (a > b)
        SWAP(int, a, b);        /* safe in an if/else thanks to do { } while (0) */
    else
        printf("no swap\n");
    printf("after SWAP: a = %d, b = %d\n", a, b);
    return 0;
}
```

### Example 3: A logging macro with file, line and variadic arguments  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

#define LOG_INFO(...)  log_msg("INFO", __FILE__, __LINE__, __VA_ARGS__)
#define LOG_ERROR(...) log_msg("ERROR", __FILE__, __LINE__, __VA_ARGS__)

#include <stdarg.h>
void log_msg(const char *level, const char *file, int line, const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    printf("[%-5s] %s:%d: ", level, file, line);
    vprintf(fmt, args);
    printf("\n");
    va_end(args);
}

#define ARRAY_LEN(a) (sizeof(a) / sizeof((a)[0]))

int main(void)
{
    double load[] = {12.5, 18.0, 22.4, 9.8};
    LOG_INFO("program started with %zu readings", ARRAY_LEN(load));
    for (size_t i = 0; i < ARRAY_LEN(load); i++)
        if (load[i] > 20)
            LOG_ERROR("reading %zu is too high: %.1f kW", i, load[i]);
    LOG_INFO("done");
    return 0;
}
```

## Practice

1. Write macros `MIN(a, b)`, `ABS(x)` and `IS_EVEN(n)` with correct parentheses.
2. Write `#define PRINT_VAR(x, fmt)` that prints the variable's name and value.
3. Show with `gcc -E` what `SWAP(int, a, b)` expands to.
4. Rewrite `SQUARE` as a `static inline` function and explain the advantages.

---

[⬅ Day 081](../Day-081-Practice-Day-Processing-a-CSV-Data-File/README.md) · [🏠 Home](../README.md) · [Day 083 ➡](../Day-083-Conditional-Compilation-Include-Guards-and-Predefined-Macros/README.md)
