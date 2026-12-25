/* Day 067 · Memory Layout, Memory Leaks and Debugging Memory Errors
 * Where things live in memory
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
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
