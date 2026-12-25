# Day 053 · Classic String Problems

_Strings_

## Interview favourites
| Problem | Idea |
|---------|------|
| Palindrome | compare from both ends (ignore case/spaces if asked) |
| Anagram | count letters of both strings in an array of 26 |
| Character frequency | counting array of 256 (or 26) |
| First non-repeating character | count, then scan again |
| Reverse words | reverse the whole string, then reverse each word |
| Remove duplicates | "seen" array |
| Longest word | track the current and best word length |
| Compress (run-length) | "aaabcc" → "a3b1c2" |
| Rotation check | is B a substring of A + A? |

## Examples

### Example 1: Palindrome and anagram checks  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <ctype.h>
#include <string.h>

int is_palindrome(const char *s)          /* ignores case and non-letters */
{
    int i = 0, j = (int)strlen(s) - 1;
    while (i < j) {
        if (!isalnum((unsigned char)s[i])) { i++; continue; }
        if (!isalnum((unsigned char)s[j])) { j--; continue; }
        if (tolower((unsigned char)s[i]) != tolower((unsigned char)s[j])) return 0;
        i++; j--;
    }
    return 1;
}

int is_anagram(const char *a, const char *b)
{
    int count[26] = {0};
    for (; *a; a++) if (isalpha((unsigned char)*a)) count[tolower((unsigned char)*a) - 'a']++;
    for (; *b; b++) if (isalpha((unsigned char)*b)) count[tolower((unsigned char)*b) - 'a']--;
    for (int i = 0; i < 26; i++) if (count[i] != 0) return 0;
    return 1;
}

int main(void)
{
    const char *p[] = {"madam", "Was it a car or a cat I saw?", "microgrid"};
    for (int i = 0; i < 3; i++)
        printf("\"%s\" palindrome? %s\n", p[i], is_palindrome(p[i]) ? "yes" : "no");

    printf("listen / silent anagrams? %s\n", is_anagram("listen", "silent") ? "yes" : "no");
    printf("Dormitory / dirty room anagrams? %s\n", is_anagram("Dormitory", "dirty room") ? "yes" : "no");
    printf("volt / watt anagrams? %s\n", is_anagram("volt", "watt") ? "yes" : "no");
    return 0;
}
```

### Example 2: Character frequency, first non-repeating character and duplicates removed  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int main(void)
{
    const char *s = "programming";
    int freq[256] = {0};
    for (int i = 0; s[i]; i++)
        freq[(unsigned char)s[i]]++;

    printf("Frequencies in \"%s\":", s);
    for (int c = 0; c < 256; c++)
        if (freq[c]) printf(" %c=%d", c, freq[c]);
    printf("\n");

    for (int i = 0; s[i]; i++)
        if (freq[(unsigned char)s[i]] == 1) {
            printf("First non-repeating character: %c\n", s[i]);
            break;
        }

    char out[32];
    int seen[256] = {0}, k = 0;
    for (int i = 0; s[i]; i++)
        if (!seen[(unsigned char)s[i]]) {
            seen[(unsigned char)s[i]] = 1;
            out[k++] = s[i];
        }
    out[k] = '\0';
    printf("Without duplicates: %s\n", out);
    return 0;
}
```

### Example 3: Reverse the words, longest word and run-length compression  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <string.h>

void reverse_range(char *s, int i, int j)
{
    while (i < j) { char t = s[i]; s[i++] = s[j]; s[j--] = t; }
}

int main(void)
{
    char s[] = "save energy save money";
    int n = (int)strlen(s);
    reverse_range(s, 0, n - 1);                  /* "yenom evas ygrene evas" */
    for (int start = 0, i = 0; i <= n; i++)
        if (s[i] == ' ' || s[i] == '\0') {
            reverse_range(s, start, i - 1);      /* reverse each word back */
            start = i + 1;
        }
    printf("words reversed: %s\n", s);

    const char *t = "Transformers convert voltage efficiently";
    int best = 0, best_start = 0, len = 0;
    for (int i = 0; ; i++) {
        if (t[i] == ' ' || t[i] == '\0') {
            if (len > best) { best = len; best_start = i - len; }
            len = 0;
            if (t[i] == '\0') break;
        } else {
            len++;
        }
    }
    printf("longest word: %.*s (%d letters)\n", best, t + best_start, best);

    const char *r = "aaabccddddde";
    char out[64];
    int k = 0;
    for (int i = 0; r[i]; ) {
        int j = i;
        while (r[j] == r[i]) j++;
        k += snprintf(out + k, sizeof out - k, "%c%d", r[i], j - i);
        i = j;
    }
    printf("run-length of %s = %s\n", r, out);
    return 0;
}
```

## Practice

1. Check whether one string is a rotation of another ("abcd" and "cdab").
2. Find the most frequent character of a sentence.
3. Remove extra spaces so that words are separated by exactly one space.
4. Count the occurrences of each word in a sentence.
5. Expand a run-length string "a3b1c2" back to "aaabcc".

---

[⬅ Day 052](../Day-052-Character-Functions-ctype-h/README.md) · [🏠 Home](../README.md) · [Day 054 ➡](../Day-054-Arrays-of-Strings/README.md)
