/* Day 075 · Files: fopen, fclose and File Modes
 * Errors when opening files, and writing to stderr
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <errno.h>
#include <string.h>

int main(void)
{
    FILE *fp = fopen("this_file_does_not_exist.txt", "r");
    if (fp == NULL) {
        fprintf(stderr, "fopen failed: %s (errno %d)\n", strerror(errno), errno);
        perror("perror says");                     /* same message, shorter to write */
    }

    fp = fopen("demo.txt", "w");
    if (!fp) return 1;
    fputs("data\n", fp);
    fclose(fp);

    fp = fopen("demo.txt", "wx");                  /* C11: fail if the file already exists */
    if (fp == NULL)
        printf("\"wx\" refused to overwrite demo.txt\n");
    else
        fclose(fp);
    remove("demo.txt");
    return 0;
}
