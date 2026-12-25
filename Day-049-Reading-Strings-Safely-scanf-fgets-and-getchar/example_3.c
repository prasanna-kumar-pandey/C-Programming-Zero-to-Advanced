/* Day 049 · Reading Strings Safely: scanf, fgets and getchar
 * A safe read_line function and scansets
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
// Input: Smart grid project report
// Input: abc123xyz
#include <stdio.h>
#include <string.h>

/* Reads one line into buf (at most size-1 chars). Discards the rest of a too-long line.
   Returns the length, or -1 at end of input. */
int read_line(char *buf, int size)
{
    if (fgets(buf, size, stdin) == NULL)
        return -1;
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[--len] = '\0';
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }   /* throw away the rest */
    }
    return (int)len;
}

int main(void)
{
    char small[10];
    int n = read_line(small, sizeof small);
    printf("read %d characters into a 10-byte buffer: [%s]\n", n, small);

    char letters[20];
    if (scanf("%19[a-z]", letters) == 1)              /* only lowercase letters */
        printf("scanset %%[a-z] read: [%s]\n", letters);
    return 0;
}
