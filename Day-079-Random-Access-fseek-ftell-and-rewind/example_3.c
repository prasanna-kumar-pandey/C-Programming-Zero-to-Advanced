/* Day 079 · Random Access: fseek, ftell and rewind
 * ftell, rewind and reading a file backwards
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

int main(void)
{
    FILE *fp = fopen("word.txt", "w+");          /* write, then read the same file */
    if (!fp) return 1;
    fputs("EMBEDDED", fp);
    printf("position after writing: %ld\n", ftell(fp));

    rewind(fp);                                   /* back to the start */
    int first = fgetc(fp);                        /* read first, then ask the position */
    printf("first char: %c, position now %ld\n", first, ftell(fp));

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    printf("backwards: ");
    for (long i = size - 1; i >= 0; i--) {
        fseek(fp, i, SEEK_SET);
        putchar(fgetc(fp));
    }
    printf("\n");
    fclose(fp);
    remove("word.txt");
    return 0;
}
