/* Day 085 · Variadic Functions: stdarg.h
 * Joining any number of strings (NULL sentinel)
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

char *join_all(const char *sep, ...)       /* returns a malloc'ed string */
{
    va_list ap;
    size_t total = 1, parts = 0;
    va_start(ap, sep);
    for (const char *s = va_arg(ap, const char *); s; s = va_arg(ap, const char *)) {
        total += strlen(s);
        parts++;
    }
    va_end(ap);
    if (parts > 1) total += (parts - 1) * strlen(sep);

    char *out = malloc(total);
    if (!out) return NULL;
    out[0] = '\0';
    va_start(ap, sep);                     /* a second pass needs a new va_start */
    size_t k = 0;
    for (const char *s = va_arg(ap, const char *); s; s = va_arg(ap, const char *)) {
        if (k++) strcat(out, sep);
        strcat(out, s);
    }
    va_end(ap);
    return out;
}

int main(void)
{
    char *path = join_all("/", "home", "student", "c-course", "notes", (char *)NULL);
    char *list = join_all(", ", "R", "L", "C", (char *)NULL);
    if (path && list) printf("%s\n%s\n", path, list);
    free(path);
    free(list);
    return 0;
}
