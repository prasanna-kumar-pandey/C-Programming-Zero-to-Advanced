/* Day 053 · Classic String Problems
 * Reverse the words, longest word and run-length compression
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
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
