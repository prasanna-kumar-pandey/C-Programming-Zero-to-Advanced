/* Day 052 · Character Functions: ctype.h
 * Toggle case, title case and a password check
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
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
