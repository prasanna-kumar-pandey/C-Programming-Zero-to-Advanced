/* Day 053 · Classic String Problems
 * Palindrome and anagram checks
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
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
