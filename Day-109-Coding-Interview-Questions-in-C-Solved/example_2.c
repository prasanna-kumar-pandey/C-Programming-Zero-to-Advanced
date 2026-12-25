/* Day 109 · Coding Interview Questions in C (Solved)
 * Spiral matrix, string permutations and the longest palindrome substring
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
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
