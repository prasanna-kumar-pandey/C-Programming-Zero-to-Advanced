/* Day 050 · The String Library: string.h
 * strlen, strcpy, strcat, strcmp
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>
#include <string.h>

int main(void)
{
    char first[30] = "Prasanna";
    char last[] = "Pandey";
    char full[60];

    printf("strlen(\"%s\") = %zu\n", first, strlen(first));

    strcpy(full, first);              /* full = "Prasanna" */
    strcat(full, " ");                /* full = "Prasanna " */
    strcat(full, last);               /* full = "Prasanna Pandey" */
    printf("full name: %s (%zu chars)\n", full, strlen(full));

    const char *words[] = {"apple", "Apple", "banana", "apple"};
    for (int i = 1; i < 4; i++) {
        int r = strcmp(words[0], words[i]);
        printf("strcmp(\"%s\", \"%s\") = %d -> %s\n", words[0], words[i], r,
               r == 0 ? "equal" : r < 0 ? "first comes before" : "first comes after");
    }
    printf("strncmp(\"EE101\", \"EE205\", 2) = %d (first 2 chars equal)\n", strncmp("EE101", "EE205", 2));
    return 0;
}
