/* Day 109 · Coding Interview Questions in C (Solved)
 * Tricky memory questions: implement memcpy, memmove and a safe strdup
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void *my_memcpy(void *dst, const void *src, size_t n)
{
    unsigned char *d = dst;
    const unsigned char *s = src;
    while (n--) *d++ = *s++;
    return dst;
}

void *my_memmove(void *dst, const void *src, size_t n)   /* handles overlapping regions */
{
    unsigned char *d = dst;
    const unsigned char *s = src;
    if (d < s) {
        while (n--) *d++ = *s++;                  /* copy forwards */
    } else if (d > s) {
        d += n; s += n;
        while (n--) *--d = *--s;                  /* copy backwards */
    }
    return dst;
}

char *my_strdup(const char *s)
{
    size_t n = strlen(s) + 1;
    char *p = malloc(n);
    return p ? my_memcpy(p, s, n) : NULL;
}

int main(void)
{
    char a[20] = "1234567890";
    my_memmove(a + 2, a, 6);                      /* overlapping: memcpy would be wrong here */
    printf("memmove overlap: %s\n", a);

    char *copy = my_strdup("interview ready");
    if (copy) { printf("strdup: %s\n", copy); free(copy); }
    return 0;
}
