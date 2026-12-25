/* Day 064 · Dynamic Memory: malloc and free
 * Functions that create data on the heap
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int *make_range(int start, int count)          /* the caller must free the result */
{
    int *a = malloc(count * sizeof *a);
    if (a == NULL) return NULL;
    for (int i = 0; i < count; i++) a[i] = start + i;
    return a;
}

char *join(const char *a, const char *b)       /* returns a new string */
{
    size_t len = strlen(a) + strlen(b) + 1;
    char *s = malloc(len);
    if (s == NULL) return NULL;
    snprintf(s, len, "%s%s", a, b);
    return s;
}

char *duplicate(const char *s)                 /* like POSIX strdup */
{
    char *copy = malloc(strlen(s) + 1);
    if (copy) strcpy(copy, s);
    return copy;
}

int main(void)
{
    int *r = make_range(100, 5);
    if (r) {
        for (int i = 0; i < 5; i++) printf("%d ", r[i]);
        printf("\n");
        free(r);
    }

    char *full = join("Smart ", "Grid");
    char *copy = duplicate(full);
    if (full && copy) {
        copy[0] = 's';
        printf("%s / %s\n", full, copy);
    }
    free(full);
    free(copy);
    return 0;
}
