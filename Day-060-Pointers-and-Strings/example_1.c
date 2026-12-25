/* Day 060 · Pointers and Strings
 * Walking through strings with pointers
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

size_t length(const char *s)
{
    const char *p = s;
    while (*p) p++;
    return (size_t)(p - s);              /* pointer difference = number of characters */
}

void copy(char *dst, const char *src)
{
    while ((*dst++ = *src++) != '\0') { }   /* copies the '\0' too, then stops */
}

int count_vowels(const char *s)
{
    int n = 0;
    for (; *s; s++)
        switch (*s | 32) {                 /* | 32 turns A-Z into a-z */
        case 'a': case 'e': case 'i': case 'o': case 'u': n++;
        }
    return n;
}

int main(void)
{
    const char *text = "Electrical Engineering";
    char buffer[40];
    copy(buffer, text);
    printf("copied: %s, length %zu, vowels %d\n", buffer, length(buffer), count_vowels(buffer));

    for (const char *p = text; *p; p++)
        if (*p == ' ') printf("space at position %td\n", p - text);
    return 0;
}
