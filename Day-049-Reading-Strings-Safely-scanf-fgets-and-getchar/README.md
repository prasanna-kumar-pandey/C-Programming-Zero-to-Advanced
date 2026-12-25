# Day 049 · Reading Strings Safely: scanf, fgets and getchar

_Strings_

## scanf("%s")
- Reads **one word** (stops at a space, tab or newline).
- **No `&`**: the array name is already an address.
- Without a width it can overflow the array. **Always give a width**: `scanf("%19s", name)` for `char name[20]`.

## fgets: read a whole line safely
```c
char line[100];
fgets(line, sizeof line, stdin);   // reads at most 99 chars + '\0', including the '\n'
line[strcspn(line, "\n")] = '\0';  // remove the newline (if any)
```
- Returns `NULL` at end of input or on error.
- Keeps the `'\n'` if it fits: remove it.
- If the line is longer than the buffer, the rest stays in the input for the next read.

## gets() — never
`gets` has no size limit and was **removed in C11** because it causes buffer overflows. Compilers warn if you use it.

## Mixing scanf and fgets
`scanf("%d", &n)` leaves the `'\n'` in the input; a following `fgets` reads an empty line. Fix: read **everything with fgets** and convert numbers with `sscanf`/`strtol`, or discard the rest of the line: `while ((c = getchar()) != '\n' && c != EOF);`.

## Scansets
`scanf("%49[^\n]", line)` reads up to 49 characters until a newline (spaces included). `%[a-z]` reads only lowercase letters.

## Examples

### Example 1: scanf with a width vs. fgets for a full line  ([`example_1.c`](example_1.c))

```c
// Input: Prasanna Kumar Pandey
// Input: NIT Kurukshetra, Haryana
#include <stdio.h>
#include <string.h>

int main(void)
{
    char first[20], rest[60];
    printf("Full name: ");
    scanf("%19s", first);                   /* reads only "Prasanna" */
    fgets(rest, sizeof rest, stdin);        /* the rest of the same line: " Kumar Pandey\n" */
    rest[strcspn(rest, "\n")] = '\0';
    printf("\nscanf read: [%s], the rest of the line was: [%s]\n", first, rest);

    char college[60];
    printf("College: ");
    if (fgets(college, sizeof college, stdin) != NULL) {
        college[strcspn(college, "\n")] = '\0';     /* remove the newline */
        printf("\nfgets read the whole line: [%s] (%zu characters)\n", college, strlen(college));
    }
    return 0;
}
```

### Example 2: Reading a number and then a line correctly  ([`example_2.c`](example_2.c))

```c
// Input: 3
// Input: Electrical Machines
#include <stdio.h>
#include <string.h>

int main(void)
{
    char buffer[100];
    int semester;

    /* Read every line with fgets, convert numbers with sscanf */
    printf("Semester: ");
    if (fgets(buffer, sizeof buffer, stdin) == NULL || sscanf(buffer, "%d", &semester) != 1) {
        printf("\nInvalid semester\n");
        return 1;
    }

    char subject[60];
    printf("Favourite subject: ");
    if (fgets(subject, sizeof subject, stdin) == NULL) return 1;
    subject[strcspn(subject, "\n")] = '\0';

    printf("\nSemester %d, favourite subject: %s\n", semester, subject);
    return 0;
}
```

### Example 3: A safe read_line function and scansets  ([`example_3.c`](example_3.c))

```c
// Input: Smart grid project report
// Input: abc123xyz
#include <stdio.h>
#include <string.h>

/* Reads one line into buf (at most size-1 chars). Discards the rest of a too-long line.
   Returns the length, or -1 at end of input. */
int read_line(char *buf, int size)
{
    if (fgets(buf, size, stdin) == NULL)
        return -1;
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[--len] = '\0';
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }   /* throw away the rest */
    }
    return (int)len;
}

int main(void)
{
    char small[10];
    int n = read_line(small, sizeof small);
    printf("read %d characters into a 10-byte buffer: [%s]\n", n, small);

    char letters[20];
    if (scanf("%19[a-z]", letters) == 1)              /* only lowercase letters */
        printf("scanset %%[a-z] read: [%s]\n", letters);
    return 0;
}
```

## Practice

1. Read a full sentence with fgets and print how many words it has.
2. Read a name with `scanf("%s")` without a width into `char s[5]` and type a long name, compiling with `-fsanitize=address`. What happens?
3. Read an integer and then a full address line correctly.
4. Use a scanset to read a date like `25-12-2025` into three integers with `scanf("%d-%d-%d", ...)`.

---

[⬅ Day 048](../Day-048-Strings-Character-Arrays-and-the-Null-Terminator/README.md) · [🏠 Home](../README.md) · [Day 050 ➡](../Day-050-The-String-Library-string-h/README.md)
