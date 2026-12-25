/* Day 067 · Memory Layout, Memory Leaks and Debugging Memory Errors
 * A memory leak and how the tools report it
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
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
