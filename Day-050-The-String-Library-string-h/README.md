# Day 050 · The String Library: string.h

_Strings_

## Most used functions (`#include <string.h>`)
| Function | Does | Note |
|----------|------|------|
| `strlen(s)` | length without the `'\0'` | returns `size_t` |
| `strcpy(dst, src)` | copy src into dst | dst must be big enough! |
| `strncpy(dst, src, n)` | copy at most n chars | may **not** add `'\0'` |
| `strcat(dst, src)` | append src to dst | dst must have room |
| `strncat(dst, src, n)` | append at most n chars | always adds `'\0'` |
| `strcmp(a, b)` | compare | <0 if a < b, 0 if equal, >0 if a > b (dictionary order by ASCII) |
| `strncmp(a, b, n)` | compare the first n chars | |
| `strchr(s, c)` / `strrchr` | first / last occurrence of a char | returns a pointer or NULL |
| `strstr(s, sub)` | first occurrence of a substring | pointer or NULL |
| `strtok(s, delims)` | split into tokens | modifies s; not reentrant |
| `strspn`, `strcspn` | length of the prefix made of / not made of given chars | |
| `memset(p, v, n)` | fill n bytes with v | |
| `memcpy(dst, src, n)` | copy n bytes (no overlap) | `memmove` if they overlap |
| `memcmp(a, b, n)` | compare n bytes | |

## Safer string building: snprintf
`snprintf(buf, sizeof buf, "%s-%d", name, roll);` never writes more than the buffer size and always adds `'\0'`. It is the safest way to copy and join strings.

## Case-insensitive compare
Not standard C; POSIX has `strcasecmp` (`<strings.h>`), Windows has `_stricmp`. Or write your own with `tolower`.

## Examples

### Example 1: strlen, strcpy, strcat, strcmp  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <string.h>

int main(void)
{
    char first[30] = "Prasanna";
    char last[] = "Pandey";
    char full[60];

    printf("strlen(\"%s\") = %zu\n", first, strlen(first));

    strcpy(full, first);              /* full = "Prasanna" */
    strcat(full, " ");                /* full = "Prasanna " */
    strcat(full, last);               /* full = "Prasanna Pandey" */
    printf("full name: %s (%zu chars)\n", full, strlen(full));

    const char *words[] = {"apple", "Apple", "banana", "apple"};
    for (int i = 1; i < 4; i++) {
        int r = strcmp(words[0], words[i]);
        printf("strcmp(\"%s\", \"%s\") = %d -> %s\n", words[0], words[i], r,
               r == 0 ? "equal" : r < 0 ? "first comes before" : "first comes after");
    }
    printf("strncmp(\"EE101\", \"EE205\", 2) = %d (first 2 chars equal)\n", strncmp("EE101", "EE205", 2));
    return 0;
}
```

### Example 2: Searching: strchr, strrchr, strstr and strtok  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    const char *path = "/home/student/projects/microgrid/report.pdf";
    const char *slash = strrchr(path, '/');             /* last '/' */
    const char *dot = strrchr(path, '.');
    printf("file name: %s, extension: %s\n", slash + 1, dot + 1);

    const char *email = "prasanna@example.com";
    const char *at = strchr(email, '@');
    if (at)
        printf("user: %.*s, domain: %s\n", (int)(at - email), email, at + 1);

    const char *text = "Solar, wind and hydro are renewable sources.";
    const char *found = strstr(text, "wind");
    if (found)
        printf("\"wind\" found at position %d\n", (int)(found - text));

    char csv[] = "230.1,229.8,231.4,228.9";               /* strtok changes the string */
    double sum = 0;
    int n = 0;
    for (char *tok = strtok(csv, ","); tok != NULL; tok = strtok(NULL, ",")) {
        printf("token %d: %s\n", ++n, tok);
        sum += atof(tok);
    }
    printf("average voltage = %.2f\n", sum / n);
    return 0;
}
```

### Example 3: Safe copying with snprintf, strncpy pitfalls, and memset  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <string.h>

int main(void)
{
    char small[8];

    /* strncpy does NOT add '\0' when the source is too long */
    strncpy(small, "Kurukshetra", sizeof small);
    small[sizeof small - 1] = '\0';                 /* so add it yourself */
    printf("strncpy + manual terminator: %s\n", small);

    /* snprintf always terminates and tells you the length it wanted.
       WARNING EXPECTED: gcc even warns at compile time that the text will be cut. */
    int needed = snprintf(small, sizeof small, "%s", "Kurukshetra");
    printf("snprintf stored \"%s\" (needed %d chars, so it was cut)\n", small, needed);

    char id[32];
    snprintf(id, sizeof id, "EE-%04d-%s", 62, "B");  /* building strings safely */
    printf("student id: %s\n", id);

    char buffer[16];
    memset(buffer, '*', sizeof buffer - 1);          /* fill with stars */
    buffer[sizeof buffer - 1] = '\0';
    printf("memset: %s\n", buffer);

    char data[] = "123456789";
    memmove(data + 2, data, 5);                      /* overlapping copy: use memmove */
    printf("memmove: %s\n", data);
    return 0;
}
```

## Practice

1. Read two strings and print them in dictionary order.
2. Count how many times a word occurs in a sentence using `strstr` in a loop.
3. Split a date "25/12/2025" with `strtok` and print day, month and year.
4. Build the string "Day 007: Strings" from a number and a word using `snprintf`.
5. Find the file extension of a file name, or print "no extension".

---

[⬅ Day 049](../Day-049-Reading-Strings-Safely-scanf-fgets-and-getchar/README.md) · [🏠 Home](../README.md) · [Day 051 ➡](../Day-051-Writing-Your-Own-String-Functions/README.md)
