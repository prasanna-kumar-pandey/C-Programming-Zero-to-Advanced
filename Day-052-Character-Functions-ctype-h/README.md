# Day 052 · Character Functions: ctype.h

_Strings_

## Classifying and converting characters (`#include <ctype.h>`)
| Function | True for |
|----------|----------|
| `isalpha(c)` | letters |
| `isdigit(c)` | 0–9 |
| `isalnum(c)` | letters or digits |
| `isspace(c)` | space, `\t`, `\n`, `\r`, `\v`, `\f` |
| `isupper(c)`, `islower(c)` | upper / lower case letters |
| `ispunct(c)` | punctuation |
| `isxdigit(c)` | hexadecimal digits |
| `isprint(c)`, `iscntrl(c)` | printable / control characters |
| `toupper(c)`, `tolower(c)` | convert the case (other characters unchanged) |

## Important detail
These functions take an `int` that must be **EOF or a value representable as `unsigned char`**. If `char` is signed and holds a non-ASCII byte (e.g. from UTF-8 text), passing it directly is undefined. Cast: `isalpha((unsigned char)s[i])`.

They are faster and clearer than `c >= 'a' && c <= 'z'`, and they work with other character sets.

## Examples

### Example 1: Classifying every character of a string  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <ctype.h>

int main(void)
{
    const char *s = "Pass@word 2025! Is it STRONG?";
    int upper = 0, lower = 0, digits = 0, spaces = 0, punct = 0;

    for (int i = 0; s[i]; i++) {
        unsigned char c = (unsigned char)s[i];
        if (isupper(c)) upper++;
        else if (islower(c)) lower++;
        else if (isdigit(c)) digits++;
        else if (isspace(c)) spaces++;
        else if (ispunct(c)) punct++;
    }
    printf("\"%s\"\n", s);
    printf("upper %d, lower %d, digits %d, spaces %d, punctuation %d\n", upper, lower, digits, spaces, punct);
    return 0;
}
```

### Example 2: Toggle case, title case and a password check  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <ctype.h>
#include <string.h>

int strong_password(const char *p)
{
    int up = 0, low = 0, dig = 0, sym = 0;
    for (; *p; p++) {
        unsigned char c = (unsigned char)*p;
        up |= isupper(c) != 0;
        low |= islower(c) != 0;
        dig |= isdigit(c) != 0;
        sym |= ispunct(c) != 0;
    }
    return up && low && dig && sym;
}

int main(void)
{
    char s[] = "hello World FROM c";
    for (int i = 0; s[i]; i++) {
        unsigned char c = (unsigned char)s[i];
        s[i] = (char)(isupper(c) ? tolower(c) : toupper(c));
    }
    printf("toggled: %s\n", s);

    char t[] = "national institute of technology";
    int new_word = 1;
    for (int i = 0; t[i]; i++) {
        unsigned char c = (unsigned char)t[i];
        if (isspace(c)) new_word = 1;
        else if (new_word) { t[i] = (char)toupper(c); new_word = 0; }
    }
    printf("title case: %s\n", t);

    const char *pw[] = {"password", "Passw0rd", "Pa$$w0rd"};
    for (int i = 0; i < 3; i++)
        printf("%-10s strong? %s (length %zu)\n", pw[i], strong_password(pw[i]) ? "yes" : "no", strlen(pw[i]));
    return 0;
}
```

### Example 3: Counting words and extracting numbers from text  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <ctype.h>

int main(void)
{
    const char *text = "  Load was 45 kW at 10 am, 62 kW at noon and   38 kW at 6 pm. ";

    int words = 0, in_word = 0;
    for (int i = 0; text[i]; i++) {
        if (isspace((unsigned char)text[i])) in_word = 0;
        else if (!in_word) { in_word = 1; words++; }
    }
    printf("words: %d\n", words);

    printf("numbers found:");
    int sum = 0;
    for (int i = 0; text[i]; ) {
        if (isdigit((unsigned char)text[i])) {
            int value = 0;
            while (isdigit((unsigned char)text[i]))
                value = value * 10 + (text[i++] - '0');
            printf(" %d", value);
            sum += value;
        } else {
            i++;
        }
    }
    printf("  (sum %d)\n", sum);
    return 0;
}
```

## Practice

1. Count vowels and consonants in a sentence (ignore case).
2. Remove all non-alphanumeric characters from a string.
3. Check whether a string is a valid C identifier.
4. Convert a sentence to "camelCase" ("smart energy meter" → "smartEnergyMeter").

---

[⬅ Day 051](../Day-051-Writing-Your-Own-String-Functions/README.md) · [🏠 Home](../README.md) · [Day 053 ➡](../Day-053-Classic-String-Problems/README.md)
