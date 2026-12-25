/* Day 011 · Input with scanf, getchar and Reading Safely
 * Counting characters with getchar until end of input
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
// Input: Hello C
// Input: Good morning
#include <stdio.h>

int main(void)
{
    int c, chars = 0, lines = 0, spaces = 0;

    /* getchar returns EOF (Ctrl+D on Linux/macOS, Ctrl+Z then Enter on Windows) at the end */
    while ((c = getchar()) != EOF) {
        chars++;
        if (c == '\n') lines++;
        if (c == ' ')  spaces++;
    }
    printf("Characters: %d, lines: %d, spaces: %d\n", chars, lines, spaces);
    return 0;
}
