/* Day 094 · Debugging with gdb and Printf Debugging
 * Finding where a crash happens: backtrace
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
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
