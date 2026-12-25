# Day 067 · Memory Layout, Memory Leaks and Debugging Memory Errors

_Dynamic Memory_

## Memory layout of a C program
```
High addresses
┌──────────────────────┐
│ Stack                │ ← local variables, function calls (grows down)
│          ↓           │
│                      │
│          ↑           │
│ Heap                 │ ← malloc/calloc/realloc (grows up)
├──────────────────────┤
│ BSS                  │ ← globals/statics initialized to 0 or not initialized
├──────────────────────┤
│ Data                 │ ← initialized globals/statics
├──────────────────────┤
│ Text (code)          │ ← machine instructions, string literals (read-only)
└──────────────────────┘
Low addresses
```
`size ./program` shows the size of text, data and bss.

## Memory errors and their symptoms
| Error | Symptom |
|-------|---------|
| Memory **leak** | memory use grows; long-running programs (servers, firmware) eventually fail |
| **Buffer overflow** | corrupted data, crashes, security holes |
| **Use after free** | random wrong values, crashes later |
| **Double free** | crash ("free(): double free detected") |
| Uninitialized read | different output on every run |
| **Stack overflow** | crash from deep recursion or huge local arrays |

## Tools
- **AddressSanitizer**: `gcc -g -fsanitize=address prog.c` — reports overflows, use-after-free, leaks with file and line numbers.
- **Valgrind** (Linux): `valgrind --leak-check=full ./prog` — no recompiling needed (just `-g`).
- `-fsanitize=undefined` for undefined behaviour (overflow, bad shifts).
- On Windows: Dr. Memory, or Visual Studio's AddressSanitizer.

## Rules that prevent most bugs
1. Initialize every pointer. 2. Check every malloc. 3. Every allocation has one owner responsible for freeing it. 4. Set pointers to NULL after free. 5. Pass sizes along with buffers. 6. Test with sanitizers.

## Examples

### Example 1: Where things live in memory  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <stdlib.h>

int initialized_global = 42;      /* data segment */
int zero_global;                  /* bss segment */
const char *literal = "read-only text";   /* the text lives in a read-only section */

void show_stack(int depth)
{
    int local;
    printf("  stack frame at depth %d: %p\n", depth, (void *)&local);
    if (depth < 3) show_stack(depth + 1);
}

int main(void)
{
    static int static_local = 7;  /* data segment, not stack */
    int *heap1 = malloc(16), *heap2 = malloc(16);
    if (!heap1 || !heap2) return 1;

    printf("code (main)         : %p\n", (void *)main);
    printf("string literal      : %p\n", (void *)literal);
    printf("initialized global  : %p\n", (void *)&initialized_global);
    printf("static local        : %p\n", (void *)&static_local);
    printf("zero global (bss)   : %p\n", (void *)&zero_global);
    printf("heap block 1        : %p\n", (void *)heap1);
    printf("heap block 2        : %p\n", (void *)heap2);
    printf("stack grows with each call:\n");
    show_stack(1);

    free(heap1);
    free(heap2);
    return 0;
}
```

### Example 2: A memory leak and how the tools report it  ([`example_2.c`](example_2.c))

```c
// NOSAN NORUN   (this program leaks on purpose; run it yourself with the tools below)
// Build and check:
//   gcc -g -fsanitize=address example_2.c -o example_2 && ./example_2
//   gcc -g example_2.c -o example_2 && valgrind --leak-check=full ./example_2
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *make_label(int id)
{
    char *s = malloc(32);
    if (s) snprintf(s, 32, "SENSOR-%03d", id);
    return s;
}

int main(void)
{
    for (int i = 0; i < 3; i++) {
        char *label = make_label(i);
        printf("%s\n", label);
        /* BUG: free(label) is missing -> 3 x 32 bytes are leaked.
           The tools report: "32 bytes in 1 blocks are definitely lost ... make_label (example_2.c:...)" */
    }
    return 0;
}
```

### Example 3: The fixed version: clear ownership and cleanup on every path  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *make_label(int id)              /* returns memory the caller OWNS and must free */
{
    char *s = malloc(32);
    if (s) snprintf(s, 32, "SENSOR-%03d", id);
    return s;
}

int process(int n)
{
    int result = -1;
    double *values = NULL;
    char *name = NULL;

    values = malloc(n * sizeof *values);
    if (!values) goto cleanup;
    name = make_label(n);
    if (!name) goto cleanup;

    for (int i = 0; i < n; i++) values[i] = i * 1.5;
    printf("%s processed %d values, last = %.1f\n", name, n, values[n - 1]);
    result = 0;

cleanup:                              /* one exit point frees everything */
    free(name);
    free(values);
    return result;
}

int main(void)
{
    for (int i = 0; i < 3; i++) {
        char *label = make_label(i);
        if (!label) return 1;
        printf("%s\n", label);
        free(label);                  /* fixed: no leak */
    }
    return process(4);
}
```

## Practice

1. Run example 2 with AddressSanitizer and with Valgrind and compare the reports.
2. Write a program with a use-after-free bug and find it with `-fsanitize=address`.
3. Cause a stack overflow with infinite recursion and look at the error message.
4. Run `size` on a program before and after adding a large initialized global array.

---

[⬅ Day 066](../Day-066-Dynamic-2D-Arrays-and-Arrays-of-Strings/README.md) · [🏠 Home](../README.md) · [Day 068 ➡](../Day-068-Structures-Grouping-Related-Data/README.md)
