/* Day 052 · Character Functions: ctype.h
 * Counting words and extracting numbers from text
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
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
