# Day 060 · Pointers and Strings

_Pointers_

## char * and strings
A string is a char array, so a `char *` can walk through it:
```c
const char *s = "Hello";
while (*s) putchar(*s++);     // stops at '\0'
```

## String literal vs. char array (again, with pointers)
```c
char arr[] = "text";      // modifiable copy
char *p = "text";         // points to a read-only literal: modifying is undefined behaviour
const char *q = "text";   // correct type for a literal pointer
```
`p = "new text";` is fine (the pointer now points elsewhere); `arr = "new";` is an error.

## Pointer-style string functions
The classic library implementations use pointers:
```c
size_t len(const char *s) { const char *p = s; while (*p) p++; return p - s; }
void copy(char *d, const char *s) { while ((*d++ = *s++)) ; }
```

## Arrays of pointers to strings
`const char *names[] = {"Ann", "Bob"};` — used for menus, tables of messages, and `argv` in `main(int argc, char *argv[])`.

## Examples

### Example 1: Walking through strings with pointers  ([`example_1.c`](example_1.c))

```c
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
```

### Example 2: char array vs. pointer to a literal  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int main(void)
{
    char arr[] = "volt";
    const char *ptr = "volt";

    arr[0] = 'V';                 /* OK: arr is our own copy */
    /* ptr[0] = 'V';              would not compile (const); without const: undefined behaviour */
    printf("arr = %s, ptr = %s\n", arr, ptr);

    ptr = "ampere";               /* OK: the pointer now points to another literal */
    /* arr = "ampere";            error: an array cannot be assigned */
    printf("ptr now = %s\n", ptr);

    printf("sizeof arr = %zu, sizeof ptr = %zu\n", sizeof arr, sizeof ptr);
    return 0;
}
```

### Example 3: A table of messages and splitting a string in place  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

const char *error_messages[] = {
    "No error",
    "Over-voltage",
    "Under-voltage",
    "Over-current",
    "Earth fault",
};

int main(void)
{
    int codes[] = {0, 3, 1, 4};
    for (int i = 0; i < 4; i++)
        printf("code %d: %s\n", codes[i], error_messages[codes[i]]);

    char line[] = "R=10;L=0.1;C=100e-6";
    char *parts[5];
    int n = 0;
    char *p = line;
    parts[n++] = p;
    for (; *p; p++)
        if (*p == ';') {
            *p = '\0';                 /* end the current part */
            parts[n++] = p + 1;        /* the next part starts after it */
        }
    for (int i = 0; i < n; i++)
        printf("part %d: %s\n", i + 1, parts[i]);
    return 0;
}
```

## Practice

1. Write `int my_strcmp(const char *a, const char *b)` with pointers only.
2. Write `char *my_strchr(const char *s, int c)`.
3. Reverse a string in place using two char pointers.
4. Count the words in a string using only a pointer (no index variable).

---

[⬅ Day 059](../Day-059-Pointers-and-Functions-Call-by-Reference/README.md) · [🏠 Home](../README.md) · [Day 061 ➡](../Day-061-Pointers-to-Pointers-Arrays-of-Pointers-and-Pointers-to-Arrays/README.md)
