/* Day 067 · Memory Layout, Memory Leaks and Debugging Memory Errors
 * The fixed version: clear ownership and cleanup on every path
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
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
