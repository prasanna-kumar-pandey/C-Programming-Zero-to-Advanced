/* Day 108 · C Theory Questions for Interviews and Exams
 * Recursive main and what runs around main
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>
#include <stdlib.h>

int global_initialized = 7;            /* set up before main runs */

void at_end(void) { printf("atexit: runs after main returns\n"); }

int main(void)
{
    static int depth = 0;
    if (depth == 0) {
        atexit(at_end);
        printf("global_initialized is already %d when main starts\n", global_initialized);
    }
    if (depth < 3) {
        printf("main called with depth %d\n", depth);
        depth++;
        main();                       /* legal in C (not in C++) */
    }
    return 0;
}
