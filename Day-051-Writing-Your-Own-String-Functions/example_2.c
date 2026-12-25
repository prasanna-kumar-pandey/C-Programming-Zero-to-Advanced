/* Day 051 · Writing Your Own String Functions
 * Reverse, uppercase, trim and count a character
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>
#include <string.h>

void reverse(char *s)
{
    int i = 0, j = (int)strlen(s) - 1;
    while (i < j) {
        char t = s[i]; s[i] = s[j]; s[j] = t;
        i++; j--;
    }
}

void to_upper(char *s)
{
    for (; *s; s++)
        if (*s >= 'a' && *s <= 'z')
            *s -= 32;                    /* 'a' - 'A' = 32 */
}

void trim(char *s)                       /* remove spaces at both ends */
{
    int start = 0, end = (int)strlen(s) - 1;
    while (s[start] == ' ') start++;
    while (end >= start && s[end] == ' ') end--;
    int k = 0;
    for (int i = start; i <= end; i++) s[k++] = s[i];
    s[k] = '\0';
}

int count_char(const char *s, char c)
{
    int n = 0;
    for (; *s; s++) if (*s == c) n++;
    return n;
}

int main(void)
{
    char a[] = "transformer";
    reverse(a);
    printf("reversed: %s\n", a);

    char b[] = "power factor 0.85";
    to_upper(b);
    printf("upper: %s\n", b);

    char c[] = "    hello world   ";
    trim(c);
    printf("trimmed: [%s]\n", c);

    printf("'s' appears %d times in \"mississippi\"\n", count_char("mississippi", 's'));
    return 0;
}
