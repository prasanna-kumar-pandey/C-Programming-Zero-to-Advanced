# Day 085 · Variadic Functions: stdarg.h

_Preprocessor and Advanced C_

## Functions with a variable number of arguments
`printf` accepts any number of arguments. You can write such functions with `<stdarg.h>`:
```c
double average(int count, ...)        // at least one named parameter, then ...
{
    va_list args;
    va_start(args, count);            // start after the last named parameter
    double sum = 0;
    for (int i = 0; i < count; i++)
        sum += va_arg(args, double);  // get the next argument, giving its type
    va_end(args);                     // always call va_end
    return sum / count;
}
```

## How does the function know how many arguments there are?
It doesn't, automatically. Common methods:
1. a **count** parameter (`average(3, 1.0, 2.0, 3.0)`),
2. a **format string** (like printf),
3. a **sentinel** value at the end (`sum(1, 2, 3, -1)` or a NULL pointer).

## Rules and dangers
- Types are not checked: passing an `int` where you read `double` gives garbage.
- **Default promotions**: `char` and `short` arrive as `int`, `float` arrives as `double` → read them with `va_arg(args, int)` / `va_arg(args, double)`.
- To forward the arguments to printf-like functions use `vprintf`, `vfprintf`, `vsnprintf` with the `va_list`.
- GCC can check your printf-like function: `__attribute__((format(printf, 1, 2)))`.

## Examples

### Example 1: Sum and average with a count, max with a sentinel  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <stdarg.h>

double average(int count, ...)
{
    va_list ap;
    va_start(ap, count);
    double sum = 0;
    for (int i = 0; i < count; i++)
        sum += va_arg(ap, double);
    va_end(ap);
    return count ? sum / count : 0;
}

int max_of(int first, ...)               /* list ends with -1 */
{
    va_list ap;
    va_start(ap, first);
    int best = first;
    for (int x = va_arg(ap, int); x != -1; x = va_arg(ap, int))
        if (x > best) best = x;
    va_end(ap);
    return best;
}

int main(void)
{
    printf("average(3, ...) = %.2f\n", average(3, 10.0, 20.0, 45.0));
    printf("average(5, ...) = %.2f\n", average(5, 229.5, 230.1, 231.0, 228.8, 230.6));
    printf("max_of(...) = %d\n", max_of(12, 45, 7, 88, 23, -1));
    return 0;
}
```

### Example 2: Your own printf-style function with vsnprintf  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <stdarg.h>
#include <time.h>

/* The attribute lets gcc check the format string like it does for printf */
__attribute__((format(printf, 2, 3)))
void report(FILE *out, const char *fmt, ...)
{
    char message[200];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(message, sizeof message, fmt, ap);     /* format into a buffer safely */
    va_end(ap);
    fprintf(out, "[REPORT] %s\n", message);
}

int main(void)
{
    report(stdout, "meter %s read %d units", "EM-07", 342);
    report(stdout, "power factor %.2f, frequency %.1f Hz", 0.93, 49.98);
    report(stdout, "no arguments at all");
    return 0;
}
```

### Example 3: Joining any number of strings (NULL sentinel)  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

char *join_all(const char *sep, ...)       /* returns a malloc'ed string */
{
    va_list ap;
    size_t total = 1, parts = 0;
    va_start(ap, sep);
    for (const char *s = va_arg(ap, const char *); s; s = va_arg(ap, const char *)) {
        total += strlen(s);
        parts++;
    }
    va_end(ap);
    if (parts > 1) total += (parts - 1) * strlen(sep);

    char *out = malloc(total);
    if (!out) return NULL;
    out[0] = '\0';
    va_start(ap, sep);                     /* a second pass needs a new va_start */
    size_t k = 0;
    for (const char *s = va_arg(ap, const char *); s; s = va_arg(ap, const char *)) {
        if (k++) strcat(out, sep);
        strcat(out, s);
    }
    va_end(ap);
    return out;
}

int main(void)
{
    char *path = join_all("/", "home", "student", "c-course", "notes", (char *)NULL);
    char *list = join_all(", ", "R", "L", "C", (char *)NULL);
    if (path && list) printf("%s\n%s\n", path, list);
    free(path);
    free(list);
    return 0;
}
```

## Practice

1. Write `int count_positive(int n, ...)`.
2. Write `void print_all(const char *types, ...)` where `types` is like `"ids"` (int, double, string).
3. Write `void error_exit(const char *fmt, ...)` that prints to stderr and exits with code 1.
4. What goes wrong with `average(2, 1, 2)` (ints instead of doubles)? Try it.

---

[⬅ Day 084](../Day-084-Command-Line-Arguments-argc-and-argv/README.md) · [🏠 Home](../README.md) · [Day 086 ➡](../Day-086-The-Standard-Library-Toolbox-stdlib-h/README.md)
