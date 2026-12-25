# Day 051 · Writing Your Own String Functions

_Strings_

## Why write them yourself?
Interviewers love "implement strlen/strcpy/strcmp/strrev without the library". It tests loops, `'\0'` handling and pointers. Writing them also shows exactly what the library does.

## Patterns
```c
size_t my_strlen(const char *s) {
    size_t n = 0;
    while (s[n] != '\0') n++;
    return n;
}
void my_strcpy(char *dst, const char *src) {
    while ((*dst++ = *src++) != '\0') ;     // copy including the '\0'
}
```
- Use `const char *` for strings you only read.
- Remember to write the final `'\0'` in the destination.
- The caller is responsible for making the destination large enough (that is why `strcpy` is dangerous).

## Examples

### Example 1: my_strlen, my_strcpy, my_strcat and my_strcmp  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

size_t my_strlen(const char *s)
{
    size_t n = 0;
    while (s[n] != '\0')
        n++;
    return n;
}

void my_strcpy(char *dst, const char *src)
{
    int i = 0;
    while (src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';                 /* don't forget the terminator */
}

void my_strcat(char *dst, const char *src)
{
    my_strcpy(dst + my_strlen(dst), src);   /* copy to the end of dst */
}

int my_strcmp(const char *a, const char *b)
{
    int i = 0;
    while (a[i] != '\0' && a[i] == b[i])
        i++;
    return (unsigned char)a[i] - (unsigned char)b[i];
}

int main(void)
{
    char buf[50];
    my_strcpy(buf, "Micro");
    my_strcat(buf, "grid");
    printf("buf = %s, length = %zu\n", buf, my_strlen(buf));
    printf("my_strcmp(\"abc\", \"abd\") = %d\n", my_strcmp("abc", "abd"));
    printf("my_strcmp(\"abc\", \"abc\") = %d\n", my_strcmp("abc", "abc"));
    printf("my_strcmp(\"b\", \"abc\") = %d\n", my_strcmp("b", "abc"));
    return 0;
}
```

### Example 2: Reverse, uppercase, trim and count a character  ([`example_2.c`](example_2.c))

```c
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
```

### Example 3: Find a substring and replace a character  ([`example_3.c`](example_3.c))

```c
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
```

## Practice

1. Write `my_strncpy` that always terminates the destination.
2. Write `int my_atoi(const char *s)` that handles an optional sign.
3. Write `void remove_char(char *s, char c)` that deletes every occurrence of c.
4. Write `int ends_with(const char *s, const char *suffix)`.

---

[⬅ Day 050](../Day-050-The-String-Library-string-h/README.md) · [🏠 Home](../README.md) · [Day 052 ➡](../Day-052-Character-Functions-ctype-h/README.md)
