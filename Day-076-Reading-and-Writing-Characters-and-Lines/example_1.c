/* Day 076 · Reading and Writing Characters and Lines
 * Copy a file character by character and count it
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>
#include <ctype.h>

int main(void)
{
    FILE *out = fopen("source.txt", "w");
    if (!out) return 1;
    fputs("Kirchhoff's current law: the sum of currents\n", out);
    fputs("entering a node equals the sum leaving it.\n", out);
    fputs("KVL: the sum of voltages around a loop is zero.\n", out);
    fclose(out);

    FILE *src = fopen("source.txt", "r");
    FILE *dst = fopen("copy_upper.txt", "w");
    if (!src || !dst) { perror("open"); return 1; }

    int c, chars = 0, words = 0, lines = 0, in_word = 0;
    while ((c = fgetc(src)) != EOF) {
        fputc(toupper(c), dst);           /* copy, converted to upper case */
        chars++;
        if (c == '\n') lines++;
        if (isspace(c)) in_word = 0;
        else if (!in_word) { in_word = 1; words++; }
    }
    fclose(src);
    fclose(dst);
    printf("%d lines, %d words, %d characters\n", lines, words, chars);

    FILE *check = fopen("copy_upper.txt", "r");
    char line[100];
    if (check && fgets(line, sizeof line, check)) printf("first line of the copy: %s", line);
    if (check) fclose(check);
    remove("source.txt");
    remove("copy_upper.txt");
    return 0;
}
