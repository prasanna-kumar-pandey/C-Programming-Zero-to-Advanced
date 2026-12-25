/* Day 080 · File Error Handling and Command-Line File Tools
 * Checking every step and returning proper exit codes
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

int copy_file(const char *from, const char *to)
{
    FILE *in = fopen(from, "rb");
    if (!in) {
        fprintf(stderr, "cannot open '%s': %s\n", from, strerror(errno));
        return 0;
    }
    FILE *out = fopen(to, "wb");
    if (!out) {
        perror(to);
        fclose(in);
        return 0;
    }
    char buf[4096];
    size_t n;
    while ((n = fread(buf, 1, sizeof buf, in)) > 0)
        if (fwrite(buf, 1, n, out) != n) { perror("write"); break; }
    int ok = !ferror(in) && !ferror(out);
    fclose(in);
    if (fclose(out) == EOF) ok = 0;        /* closing can fail too (disk full) */
    return ok;
}

int main(void)
{
    FILE *fp = fopen("original.txt", "w");
    if (!fp) return EXIT_FAILURE;
    fputs("important data\n", fp);
    fclose(fp);

    printf("copy existing file: %s\n", copy_file("original.txt", "backup.txt") ? "OK" : "FAILED");
    printf("copy missing file : %s\n", copy_file("missing.txt", "x.txt") ? "OK" : "FAILED");
    remove("original.txt");
    remove("backup.txt");
    return EXIT_SUCCESS;
}
