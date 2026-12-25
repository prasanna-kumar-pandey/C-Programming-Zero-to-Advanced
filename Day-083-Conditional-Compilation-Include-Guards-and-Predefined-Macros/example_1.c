/* Day 083 · Conditional Compilation, Include Guards and Predefined Macros
 * Debug levels chosen with -D
 */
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
