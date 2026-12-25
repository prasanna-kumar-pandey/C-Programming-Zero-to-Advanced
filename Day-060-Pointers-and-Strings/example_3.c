/* Day 060 · Pointers and Strings
 * A table of messages and splitting a string in place
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

const char *error_messages[] = {
    "No error",
    "Over-voltage",
    "Under-voltage",
    "Over-current",
    "Earth fault",
};

int main(void)
{
    int codes[] = {0, 3, 1, 4};
    for (int i = 0; i < 4; i++)
        printf("code %d: %s\n", codes[i], error_messages[codes[i]]);

    char line[] = "R=10;L=0.1;C=100e-6";
    char *parts[5];
    int n = 0;
    char *p = line;
    parts[n++] = p;
    for (; *p; p++)
        if (*p == ';') {
            *p = '\0';                 /* end the current part */
            parts[n++] = p + 1;        /* the next part starts after it */
        }
    for (int i = 0; i < n; i++)
        printf("part %d: %s\n", i + 1, parts[i]);
    return 0;
}
