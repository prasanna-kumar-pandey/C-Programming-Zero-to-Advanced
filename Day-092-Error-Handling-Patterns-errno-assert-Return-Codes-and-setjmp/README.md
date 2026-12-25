# Day 092 · Error Handling Patterns: errno, assert, Return Codes and setjmp

_Preprocessor and Advanced C_

## C has no exceptions
Errors are reported by **return values** and handled by the caller. Common conventions:
| Pattern | Example |
|---------|---------|
| return 0 / non-zero (or −1) | `int save(...)` returns 0 on success |
| return NULL | `malloc`, `fopen` |
| return a status enum, result through a pointer | `Status parse(const char *s, double *out)` |
| `errno` + a special return value | library functions |
| print and `exit(EXIT_FAILURE)` | fatal errors in small programs |
| `goto cleanup` | free resources on every error path |

## assert
`#include <assert.h>` — `assert(n > 0);` aborts with file and line if the condition is false. For **programmer mistakes** (things that must never happen), not for user input. Disabled when `NDEBUG` is defined (`gcc -DNDEBUG` for release).

## errno
Set by library functions on error (`EDOM`, `ERANGE`, `ENOENT`, `ENOMEM`…). Set `errno = 0` before the call, check after. `perror`/`strerror` give messages.

## setjmp/longjmp
`setjmp(env)` saves the position; `longjmp(env, code)` jumps back to it from deep inside nested calls — a primitive "exception". Resources between are **not** cleaned up and local variables changed after setjmp must be `volatile`. Rarely used; good to recognise.

## Signals
`signal(SIGINT, handler)` catches Ctrl+C (for a clean shutdown). Handlers should only set a `volatile sig_atomic_t` flag.

## Examples

### Example 1: Status codes, output parameters and goto cleanup  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum { OK = 0, ERR_NULL, ERR_FORMAT, ERR_RANGE, ERR_MEMORY } Status;

const char *status_text(Status s)
{
    static const char *t[] = {"ok", "null input", "bad format", "out of range", "out of memory"};
    return t[s];
}

Status parse_voltage(const char *s, double *out)
{
    if (!s || !out) return ERR_NULL;
    char *end;
    double v = strtod(s, &end);
    if (end == s || *end != '\0') return ERR_FORMAT;
    if (v < 0 || v > 1000) return ERR_RANGE;
    *out = v;
    return OK;
}

Status build_report(const char *const inputs[], int n, char **report)
{
    Status st = OK;
    double *vals = malloc(n * sizeof *vals);
    char *text = malloc(256);
    if (!vals || !text) { st = ERR_MEMORY; goto cleanup; }

    double sum = 0;
    for (int i = 0; i < n; i++) {
        st = parse_voltage(inputs[i], &vals[i]);
        if (st != OK) goto cleanup;
        sum += vals[i];
    }
    snprintf(text, 256, "%d readings, average %.1f V", n, sum / n);
    *report = text;
    text = NULL;                      /* ownership passed to the caller */

cleanup:
    free(vals);
    free(text);
    return st;
}

int main(void)
{
    const char *good[] = {"230.5", "229.0", "231.5"};
    const char *bad[] = {"230.5", "23O", "231.5"};
    char *report = NULL;

    Status s = build_report(good, 3, &report);
    printf("good data: %s -> %s\n", status_text(s), s == OK ? report : "-");
    free(report);
    report = NULL;

    s = build_report(bad, 3, &report);
    printf("bad data : %s\n", status_text(s));
    return s == OK ? EXIT_SUCCESS : EXIT_FAILURE;
}
// Exit: 1
```

### Example 2: assert for programmer errors, errno for library errors  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <assert.h>
#include <errno.h>
#include <math.h>
#include <string.h>

double safe_average(const double *a, int n)
{
    assert(a != NULL);            /* a bug in the CALLER if this fails */
    assert(n > 0);
    double s = 0;
    for (int i = 0; i < n; i++) s += a[i];
    return s / n;
}

int main(void)
{
    double data[] = {2, 4, 9};
    printf("average = %.2f\n", safe_average(data, 3));
    /* safe_average(NULL, 3);  would stop with: Assertion `a != NULL' failed. */

    errno = 0;
    double r = log(-1.0);         /* domain error */
    if (errno == EDOM) printf("log(-1): %s (result %f)\n", strerror(errno), r);

    errno = 0;
    double big = exp(1000.0);     /* overflow */
    if (errno == ERANGE) printf("exp(1000): %s (result %f)\n", strerror(errno), big);
    return 0;
}
```

### Example 3: setjmp/longjmp as a simple exception mechanism  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <setjmp.h>

static jmp_buf on_error;

double divide(double a, double b)
{
    if (b == 0)
        longjmp(on_error, 1);          /* jump back to setjmp with code 1 */
    return a / b;
}

double compute(double x)
{
    return divide(100, x) + divide(50, x - 2);   /* deep inside, an error can happen */
}

int main(void)
{
    double inputs[] = {4, 2, 5};
    for (int i = 0; i < 3; i++) {
        if (setjmp(on_error) == 0) {   /* returns 0 the first time */
            printf("compute(%.0f) = %.2f\n", inputs[i], compute(inputs[i]));
        } else {                       /* returns 1 after longjmp */
            printf("compute(%.0f) failed: division by zero\n", inputs[i]);
        }
    }
    return 0;
}
```

## Practice

1. Rewrite a function of yours that prints errors so that it returns a status code instead.
2. Add asserts to your sorting functions (e.g. the array is sorted at the end).
3. Write a program that catches Ctrl+C and prints "saving and exiting" before ending.
4. Explain the difference between `assert(x > 0)` and `if (x <= 0) return ERR_RANGE;`.

---

[⬅ Day 091](../Day-091-Undefined-Behaviour-and-Common-C-Mistakes/README.md) · [🏠 Home](../README.md) · [Day 093 ➡](../Day-093-Building-Projects-with-Make-and-Makefiles/README.md)
