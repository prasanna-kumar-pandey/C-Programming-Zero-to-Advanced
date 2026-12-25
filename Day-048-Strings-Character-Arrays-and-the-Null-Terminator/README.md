# Day 048 · Strings: Character Arrays and the Null Terminator

_Strings_

## A string is an array of char ending with '\0'
C has no separate string type. A **string** is a `char` array whose last used element is the **null character** `'\0'` (value 0). Every string function finds the end by looking for this `'\0'`.

```c
char name[6] = {'R', 'a', 'v', 'i', '\0'};   // manual
char name[6] = "Ravi";                       // the same: the compiler adds '\0'
char name[]  = "Ravi";                       // size 5 (4 letters + '\0')
```
Memory of `"Ravi"`: `'R' 'a' 'v' 'i' '\0'` → **length 4, size 5**.

## Rules
- Always leave room for the `'\0'`: a 20-letter name needs `char name[21]`.
- Print with `%s` (it prints until `'\0'`). A missing `'\0'` makes printf read random memory.
- `'A'` (single quotes) is one char; `"A"` (double quotes) is a string of 2 bytes: `'A'` and `'\0'`.
- You **cannot assign** a string with `=` after declaration: `name = "Asha";` is an error. Use `strcpy` (or `snprintf`).
- You cannot compare strings with `==` (that compares addresses). Use `strcmp`.

## Array vs. pointer to a string literal
```c
char a[] = "hello";      // an array (copy of the text) that you may modify
const char *p = "hello"; // points to a read-only literal: p[0] = 'H' is undefined behaviour
```

## Examples

### Example 1: A string in memory, character by character  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

int main(void)
{
    char city[] = "Satna";

    printf("String: %s\n", city);
    printf("sizeof city = %zu (5 letters + the null character)\n", sizeof city);
    for (int i = 0; i < (int)sizeof city; i++)
        printf("city[%d] = '%c' (code %d)\n", i, city[i] ? city[i] : '0', city[i]);

    city[0] = 's';                  /* arrays can be modified */
    printf("Changed: %s\n", city);

    city[3] = '\0';                 /* cut the string early */
    printf("Cut at index 3: %s\n", city);
    return 0;
}
```

### Example 2: Different ways to create strings  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int main(void)
{
    char a[10] = {'C', 'o', 'd', 'e', '\0'};   /* manual terminator */
    char b[10] = "Code";                       /* rest of the array is filled with '\0' */
    char c[] = "Code";                         /* exact size 5 */
    const char *d = "Code";                    /* pointer to a read-only literal */
    char e[4] = {'C', 'o', 'd', 'e'};          /* NO terminator: not a string! */

    printf("a = %s, b = %s, c = %s, d = %s\n", a, b, c, d);
    printf("sizeof a = %zu, sizeof c = %zu, sizeof d = %zu (pointer)\n", sizeof a, sizeof c, sizeof d);
    printf("e printed safely with a length limit: %.4s\n", e);  /* never use plain %s on e */
    printf("'A' takes %zu byte(s) as a char, \"A\" takes %zu bytes\n", sizeof(char), sizeof "A");
    return 0;
}
```

### Example 3: Walking through a string until '\0'  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

int main(void)
{
    char msg[] = "Power to the people";
    int length = 0, spaces = 0;

    for (int i = 0; msg[i] != '\0'; i++) {    /* the classic string loop */
        length++;
        if (msg[i] == ' ') spaces++;
    }
    printf("\"%s\" has %d characters and %d spaces\n", msg, length, spaces);

    printf("Every other character: ");
    for (int i = 0; i < length; i += 2)        /* NOT "msg[i]; i += 2": stepping by 2 could jump over the '\0' */
        putchar(msg[i]);
    putchar('\n');

    printf("Backwards: ");
    for (int i = length - 1; i >= 0; i--)
        putchar(msg[i]);
    putchar('\n');
    return 0;
}
```

## Practice

1. Declare your name as a string and print each character with its ASCII code.
2. Find the length of a string without using any library function.
3. Replace every space in a string by an underscore.
4. Why is `char s[5] = "Hello";` a problem? Compile it with `-Wall`.

---

[⬅ Day 047](../Day-047-Classic-Array-Problems/README.md) · [🏠 Home](../README.md) · [Day 049 ➡](../Day-049-Reading-Strings-Safely-scanf-fgets-and-getchar/README.md)
