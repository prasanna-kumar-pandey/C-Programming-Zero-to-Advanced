/* Day 075 · Files: fopen, fclose and File Modes
 * Write a file, then read it back
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

int main(void)
{
    FILE *fp = fopen("notes.txt", "w");
    if (fp == NULL) {
        perror("Cannot create notes.txt");
        return 1;
    }
    fprintf(fp, "C file handling notes\n");
    fprintf(fp, "1. Always check fopen\n");
    fprintf(fp, "2. Always call fclose\n");
    fclose(fp);
    printf("notes.txt written\n");

    fp = fopen("notes.txt", "r");
    if (fp == NULL) {
        perror("Cannot open notes.txt");
        return 1;
    }
    char line[100];
    int n = 0;
    while (fgets(line, sizeof line, fp) != NULL)
        printf("line %d: %s", ++n, line);
    fclose(fp);
    remove("notes.txt");          /* delete the file (cleanup for this example) */
    return 0;
}
