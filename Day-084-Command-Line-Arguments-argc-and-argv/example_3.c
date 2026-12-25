/* Day 084 · Command-Line Arguments: argc and argv
 * Options like -n, -u and file names (a mini word counter)
 * Compile: gcc example_3.c -o example_3 -lm
 */
// Run: ./example_3 -l -w sample.txt
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main(int argc, char *argv[])
{
    int show_lines = 0, show_words = 0, files = 0;

    FILE *demo = fopen("sample.txt", "w");          /* create a file to count (for this demo) */
    if (demo) { fputs("C is fast.\nC is portable.\nC is everywhere.\n", demo); fclose(demo); }

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-l") == 0) { show_lines = 1; continue; }
        if (strcmp(argv[i], "-w") == 0) { show_words = 1; continue; }
        if (argv[i][0] == '-') { fprintf(stderr, "unknown option %s\n", argv[i]); return 1; }

        FILE *fp = fopen(argv[i], "r");
        if (!fp) { perror(argv[i]); continue; }
        files++;
        int c, lines = 0, words = 0, in_word = 0;
        while ((c = fgetc(fp)) != EOF) {
            if (c == '\n') lines++;
            if (isspace(c)) in_word = 0;
            else if (!in_word) { in_word = 1; words++; }
        }
        fclose(fp);
        if (show_lines) printf("%6d lines ", lines);
        if (show_words) printf("%6d words ", words);
        printf(" %s\n", argv[i]);
    }
    if (files == 0) fprintf(stderr, "usage: %s [-l] [-w] file...\n", argv[0]);
    remove("sample.txt");
    return 0;
}
