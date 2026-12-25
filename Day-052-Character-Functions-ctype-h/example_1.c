/* Day 052 · Character Functions: ctype.h
 * Classifying every character of a string
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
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
