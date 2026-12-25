# Day 109 · Coding Interview Questions in C (Solved)

_Interview Preparation_

## The most asked coding questions
1. Reverse a string / a number / a linked list
2. Check palindrome / Armstrong / prime / perfect number
3. Fibonacci and factorial (iterative and recursive)
4. Swap two numbers without a third variable
5. Count vowels, words, characters
6. Find the second largest element / remove duplicates
7. Implement `strlen`, `strcpy`, `strcmp`, `atoi` yourself
8. Matrix multiplication, transpose
9. Binary search, bubble sort
10. Count set bits / check power of two
11. Find the missing number
12. Detect a loop in a linked list

Most of these were solved in earlier lessons. Below are compact solutions to a few more that interviewers like.

## Examples

### Example 1: my_atoi, endianness-free byte reversal, and power of two  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <limits.h>
#include <ctype.h>

int my_atoi(const char *s, int *ok)              /* with sign, spaces and overflow check */
{
    *ok = 0;
    while (isspace((unsigned char)*s)) s++;
    int sign = 1;
    if (*s == '+' || *s == '-') { if (*s == '-') sign = -1; s++; }
    if (!isdigit((unsigned char)*s)) return 0;
    long long v = 0;
    while (isdigit((unsigned char)*s)) {
        v = v * 10 + (*s++ - '0');
        if (sign * v > INT_MAX || sign * v < INT_MIN) return 0;
    }
    if (*s != '\0') return 0;
    *ok = 1;
    return (int)(sign * v);
}

unsigned reverse_bits(unsigned x)
{
    unsigned r = 0;
    for (int i = 0; i < 32; i++) { r = (r << 1) | (x & 1); x >>= 1; }
    return r;
}

int main(void)
{
    const char *tests[] = {"  -1234", "+56", "99999999999", "12x"};
    for (int i = 0; i < 4; i++) {
        int ok, v = my_atoi(tests[i], &ok);
        if (ok) printf("my_atoi(\"%s\") = %d\n", tests[i], v);
        else    printf("my_atoi(\"%s\") -> invalid\n", tests[i]);
    }
    printf("reverse_bits(1) = 0x%08X\n", reverse_bits(1));
    for (unsigned n = 0; n <= 16; n += 4)
        printf("%u is %sa power of two\n", n, (n && !(n & (n - 1))) ? "" : "not ");
    return 0;
}
```

### Example 2: Spiral matrix, string permutations and the longest palindrome substring  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <string.h>

void permute(char *s, int l, int r)
{
    if (l == r) { printf("%s ", s); return; }
    for (int i = l; i <= r; i++) {
        char t = s[l]; s[l] = s[i]; s[i] = t;       /* choose */
        permute(s, l + 1, r);
        t = s[l]; s[l] = s[i]; s[i] = t;            /* undo */
    }
}

int main(void)
{
    int m[3][4] = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}};
    int top = 0, bottom = 2, left = 0, right = 3;
    printf("spiral:");
    while (top <= bottom && left <= right) {
        for (int j = left; j <= right; j++) printf(" %d", m[top][j]);
        top++;
        for (int i = top; i <= bottom; i++) printf(" %d", m[i][right]);
        right--;
        if (top <= bottom) { for (int j = right; j >= left; j--) printf(" %d", m[bottom][j]); bottom--; }
        if (left <= right) { for (int i = bottom; i >= top; i--) printf(" %d", m[i][left]); left++; }
    }

    char s[] = "ABC";
    printf("\npermutations of ABC: ");
    permute(s, 0, 2);

    const char *t = "forgeeksskeegfor";
    int best_start = 0, best_len = 1, n = (int)strlen(t);
    for (int c = 0; c < n; c++)
        for (int odd = 0; odd < 2; odd++) {          /* expand around each centre */
            int lo = c, hi = c + odd;
            while (lo >= 0 && hi < n && t[lo] == t[hi]) { lo--; hi++; }
            if (hi - lo - 1 > best_len) { best_len = hi - lo - 1; best_start = lo + 1; }
        }
    printf("\nlongest palindrome in %s: %.*s\n", t, best_len, t + best_start);
    return 0;
}
```

### Example 3: Tricky memory questions: implement memcpy, memmove and a safe strdup  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void *my_memcpy(void *dst, const void *src, size_t n)
{
    unsigned char *d = dst;
    const unsigned char *s = src;
    while (n--) *d++ = *s++;
    return dst;
}

void *my_memmove(void *dst, const void *src, size_t n)   /* handles overlapping regions */
{
    unsigned char *d = dst;
    const unsigned char *s = src;
    if (d < s) {
        while (n--) *d++ = *s++;                  /* copy forwards */
    } else if (d > s) {
        d += n; s += n;
        while (n--) *--d = *--s;                  /* copy backwards */
    }
    return dst;
}

char *my_strdup(const char *s)
{
    size_t n = strlen(s) + 1;
    char *p = malloc(n);
    return p ? my_memcpy(p, s, n) : NULL;
}

int main(void)
{
    char a[20] = "1234567890";
    my_memmove(a + 2, a, 6);                      /* overlapping: memcpy would be wrong here */
    printf("memmove overlap: %s\n", a);

    char *copy = my_strdup("interview ready");
    if (copy) { printf("strdup: %s\n", copy); free(copy); }
    return 0;
}
```

## Practice

1. Reverse each word of a sentence in place.
2. Find the first non-repeating character in a string in O(n).
3. Rotate a matrix by 90 degrees in place.
4. Implement `strstr` yourself.
5. Write a function that returns 1 if a number is a palindrome in binary (e.g. 9 = 1001).

---

[⬅ Day 108](../Day-108-C-Theory-Questions-for-Interviews-and-Exams/README.md) · [🏠 Home](../README.md)
