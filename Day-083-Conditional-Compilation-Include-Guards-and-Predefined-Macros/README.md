# Day 083 · Conditional Compilation, Include Guards and Predefined Macros

_Preprocessor and Advanced C_

## Choosing code at compile time
```c
#if defined(DEBUG) && DEBUG > 1
    printf("very detailed log\n");
#elif defined(DEBUG)
    printf("log\n");
#else
    /* release build: no logging */
#endif
```
- `#ifdef X` = `#if defined(X)`, `#ifndef X` = `#if !defined(X)`.
- Define macros from the **command line**: `gcc -DDEBUG=2 prog.c` (no code change needed).
- `#error "message"` stops compilation (e.g. unsupported platform); `#warning` only warns (C23, GCC extension before).

## Uses
- **Debug vs. release** builds
- **Platform-specific code** (`_WIN32`, `__linux__`, `__APPLE__`, `__AVR__`, `__arm__`)
- **Feature switches** (`#if USE_FLOAT`)
- **Include guards** in headers
- Temporarily disabling a block: `#if 0 … #endif` (safer than nested comments)

## Predefined macros
| Macro | Value |
|-------|-------|
| `__FILE__`, `__LINE__` | current file name and line |
| `__func__` | current function name (a variable, C99) |
| `__DATE__`, `__TIME__` | compilation date and time |
| `__STDC_VERSION__` | 199901L (C99), 201112L (C11), 201710L (C17), 202311L (C23) |
| `__GNUC__`, `_MSC_VER`, `__clang__` | compiler |
| `NDEBUG` | when defined, `assert()` is disabled |

## #pragma
Compiler-specific instructions: `#pragma once`, `#pragma pack(1)`, `#pragma GCC diagnostic ignored "-Wunused"`, `#pragma omp parallel for` (OpenMP).

## Examples

### Example 1: Debug levels chosen with -D  ([`example_1.c`](example_1.c))

```c
// Compile: gcc -DDEBUG_LEVEL=2 example_1.c -o example_1
// Run: ./example_1
// Also try: gcc example_1.c -o example_1   (no debug output)
#include <stdio.h>

#ifndef DEBUG_LEVEL
#define DEBUG_LEVEL 0
#endif

#if DEBUG_LEVEL >= 1
#define DBG1(...) printf("[debug] " __VA_ARGS__)
#else
#define DBG1(...) ((void)0)
#endif

#if DEBUG_LEVEL >= 2
#define DBG2(...) printf("[trace] " __VA_ARGS__)
#else
#define DBG2(...) ((void)0)
#endif

int main(void)
{
    int total = 0;
    DBG1("starting the loop\n");
    for (int i = 1; i <= 4; i++) {
        total += i * i;
        DBG2("i = %d, total = %d\n", i, total);
    }
    printf("sum of squares = %d (built with DEBUG_LEVEL %d)\n", total, DEBUG_LEVEL);
    return 0;
}
```

### Example 2: Platform detection and predefined macros  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

#if defined(_WIN32)
    #define PLATFORM "Windows"
    #define PATH_SEP '\\'
#elif defined(__APPLE__)
    #define PLATFORM "macOS"
    #define PATH_SEP '/'
#elif defined(__linux__)
    #define PLATFORM "Linux"
    #define PATH_SEP '/'
#else
    #define PLATFORM "unknown"
    #define PATH_SEP '/'
#endif

#if __STDC_VERSION__ < 199901L
#error "This program needs C99 or newer"
#endif

void where_am_i(void)
{
    printf("in function %s, file %s, line %d\n", __func__, __FILE__, __LINE__);
}

int main(void)
{
    printf("platform: %s, path separator: %c\n", PLATFORM, PATH_SEP);
    printf("C standard: %ld\n", __STDC_VERSION__);
#ifdef __clang__
    printf("compiler: clang %d.%d\n", __clang_major__, __clang_minor__);
#elif defined(__GNUC__)
    printf("compiler: gcc %d.%d\n", __GNUC__, __GNUC_MINOR__);
#elif defined(_MSC_VER)
    printf("compiler: MSVC %d\n", _MSC_VER);
#endif
    where_am_i();

#if 0
    printf("this block is switched off: a clean way to disable code\n");
#endif
    return 0;
}
```

### Example 3: Feature switches: one source, two builds  ([`example_3.c`](example_3.c))

```c
// Compile: gcc example_3.c -o example_3 -lm
// Run: ./example_3
// Try also: gcc -DUSE_FLOAT example_3.c -o example_3 -lm
#include <stdio.h>
#include <math.h>

#ifdef USE_FLOAT
typedef float real;
#define REAL_NAME "float"
#define SQRT sqrtf
#else
typedef double real;
#define REAL_NAME "double"
#define SQRT sqrt
#endif

_Static_assert(sizeof(real) >= 4, "real must be at least 32 bits");

int main(void)
{
    real x = 2;
    printf("type %s (%zu bytes): sqrt(2) = %.15f\n", REAL_NAME, sizeof x, (double)SQRT(x));
    return 0;
}
```

## Practice

1. Add a `-DVERBOSE` option to one of your earlier programs that prints extra information.
2. Write a header with an include guard and include it twice to see that it works.
3. Use `#error` to stop compilation if `BUFFER_SIZE` is not defined.
4. Print `__DATE__`, `__TIME__`, `__FILE__`, `__LINE__` and `__func__` from a function.

---

[⬅ Day 082](../Day-082-Preprocessor-Macros-define-Function-like-Macros-and/README.md) · [🏠 Home](../README.md) · [Day 084 ➡](../Day-084-Command-Line-Arguments-argc-and-argv/README.md)
