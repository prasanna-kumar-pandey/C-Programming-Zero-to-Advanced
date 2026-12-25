# Day 094 · Debugging with gdb and Printf Debugging

_Preprocessor and Advanced C_

## Debugging strategies
1. **Read the warnings** (`-Wall -Wextra`). Many bugs end here.
2. **Reproduce** the bug with the smallest input.
3. **printf debugging**: print variables at key points (to `stderr`, which is not buffered).
4. **Sanitizers**: `-fsanitize=address,undefined` pinpoint memory errors.
5. **A debugger** (gdb, lldb, VS Code, Code::Blocks, Visual Studio): stop the program and inspect it.

## gdb essentials (compile with `-g -O0`)
| Command | Does |
|---------|------|
| `gdb ./prog` | start gdb |
| `run [args]` / `r` | run the program |
| `break main` / `b file.c:25` | breakpoint at a function / line |
| `next` / `n` | execute the next line (step over calls) |
| `step` / `s` | step into a function |
| `continue` / `c` | run to the next breakpoint |
| `print x` / `p arr[3]` / `p *ptr` | show a value |
| `display x` | show x after every step |
| `watch total` | stop when a variable changes |
| `backtrace` / `bt` | the call stack (where a crash happened) |
| `info locals` | all local variables |
| `finish` | run until the current function returns |
| `quit` / `q` | exit |

After a **segmentation fault**, run the program in gdb and type `bt`: it shows the exact line and the chain of calls.

In VS Code: install the C/C++ extension, click left of a line number to set a breakpoint, press F5.

## Examples

### Example 1: A buggy program to practise with gdb (the bugs are explained)  ([`example_1.c`](example_1.c))

```c
// Practise: gcc -g -O0 example_1.c -o example_1 && gdb ./example_1
//   (gdb) break average
//   (gdb) run
//   (gdb) next          ... repeat, and watch 'sum' and 'i' with: display sum   display i
//   (gdb) print values[i]
// This version is FIXED; the comments show the original bugs.
#include <stdio.h>

double average(const int *values, int n)
{
    int sum = 0;
    for (int i = 0; i < n; i++)          /* bug 1 was: i <= n  (reads past the end) */
        sum += values[i];
    return (double)sum / n;              /* bug 2 was: sum / n (integer division) */
}

int main(void)
{
    int marks[] = {78, 85, 92, 66};
    printf("average = %.2f\n", average(marks, 4));
    return 0;
}
```

### Example 2: printf debugging with a DEBUG macro that prints to stderr  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

#ifdef NDEBUG
#define DEBUG(...) ((void)0)
#else
#define DEBUG(...) (fprintf(stderr, "%s:%d %s(): ", __FILE__, __LINE__, __func__), fprintf(stderr, __VA_ARGS__))
#endif

int binary_search(const int *a, int n, int key)
{
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        DEBUG("lo=%d hi=%d mid=%d a[mid]=%d\n", lo, hi, mid, a[mid]);
        if (a[mid] == key) return mid;
        if (a[mid] < key) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}

int main(void)
{
    int a[] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    printf("index of 23: %d\n", binary_search(a, 10, 23));
    return 0;
}
```

### Example 3: Finding where a crash happens: backtrace  ([`example_3.c`](example_3.c))

```c
// NORUN  (this program crashes on purpose)
// gcc -g -O0 example_3.c -o example_3 && gdb ./example_3
//   (gdb) run        -> Program received signal SIGSEGV, Segmentation fault.
//   (gdb) bt         -> #0 total_length (names=..., n=4) at example_3.c:...
//                       #1 main () at example_3.c:...
//   (gdb) print i    -> 2      (gdb) print names[i]  -> 0x0   (a NULL entry!)
// Or compile with -fsanitize=address for a report without gdb.
#include <stdio.h>
#include <string.h>

size_t total_length(const char *names[], int n)
{
    size_t total = 0;
    for (int i = 0; i < n; i++)
        total += strlen(names[i]);      /* crashes when names[i] is NULL */
    return total;
}

int main(void)
{
    const char *names[] = {"Ohm", "Volta", NULL, "Faraday"};
    printf("total length = %zu\n", total_length(names, 4));
    return 0;
}
```

## Practice

1. Set a breakpoint in a recursive function (e.g. factorial) and use `bt` to see the stack of calls.
2. Use `watch` to find where a variable gets a wrong value.
3. Debug example 3 in VS Code with breakpoints.
4. Introduce an off-by-one bug in a loop and find it with gdb.

---

[⬅ Day 093](../Day-093-Building-Projects-with-Make-and-Makefiles/README.md) · [🏠 Home](../README.md) · [Day 095 ➡](../Day-095-Static-and-Dynamic-Libraries/README.md)
