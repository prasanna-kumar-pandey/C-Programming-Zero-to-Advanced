/* Day 053 · Classic String Problems
 * Character frequency, first non-repeating character and duplicates removed
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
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
