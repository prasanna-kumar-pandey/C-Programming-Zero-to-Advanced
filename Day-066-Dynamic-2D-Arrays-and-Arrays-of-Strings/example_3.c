/* Day 066 · Dynamic 2D Arrays and Arrays of Strings
 * A dynamic list of words read from input
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
// Input: voltage current resistance power energy frequency
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    char **words = NULL;
    int count = 0, capacity = 0;
    char buf[64];

    while (scanf("%63s", buf) == 1) {
        if (count == capacity) {
            capacity = capacity ? capacity * 2 : 2;
            char **tmp = realloc(words, capacity * sizeof *tmp);
            if (!tmp) break;
            words = tmp;
        }
        words[count] = malloc(strlen(buf) + 1);       /* exact size for each word */
        if (!words[count]) break;
        strcpy(words[count], buf);
        count++;
    }

    int longest = 0;
    for (int i = 1; i < count; i++)
        if (strlen(words[i]) > strlen(words[longest])) longest = i;
    printf("%d words, the longest is \"%s\"\n", count, words[longest]);

    for (int i = 0; i < count; i++) free(words[i]);   /* free each string ... */
    free(words);                                      /* ... then the array of pointers */
    return 0;
}
