/* Day 051 · Writing Your Own String Functions
 * Find a substring and replace a character
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

int my_strstr(const char *text, const char *word)     /* index of the first match or -1 */
{
    for (int i = 0; text[i]; i++) {
        int j = 0;
        while (word[j] && text[i + j] == word[j])
            j++;
        if (word[j] == '\0')
            return i;
    }
    return -1;
}

int replace_char(char *s, char from, char to)
{
    int changed = 0;
    for (int i = 0; s[i]; i++)
        if (s[i] == from) { s[i] = to; changed++; }
    return changed;
}

int main(void)
{
    const char *t = "the voltage drop across the cable";
    printf("\"drop\" at index %d, \"current\" at index %d\n", my_strstr(t, "drop"), my_strstr(t, "current"));

    char s[] = "2025-11-26";
    int n = replace_char(s, '-', '/');
    printf("%s (%d replacements)\n", s, n);
    return 0;
}
