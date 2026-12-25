/* Day 080 · File Error Handling and Command-Line File Tools
 * feof vs. ferror and temporary files
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

int main(void)
{
    FILE *tmp = tmpfile();                    /* deleted automatically when closed */
    if (!tmp) { perror("tmpfile"); return 1; }
    for (int i = 1; i <= 5; i++) fprintf(tmp, "%d\n", i * i);
    rewind(tmp);

    int x, sum = 0;
    while (fscanf(tmp, "%d", &x) == 1) sum += x;

    if (feof(tmp))       printf("stopped because the end of the file was reached; sum = %d\n", sum);
    else if (ferror(tmp)) printf("stopped because of a read error\n");
    else                 printf("stopped because of bad data\n");
    fclose(tmp);

    if (rename("no_such_file.txt", "new.txt") != 0)
        perror("rename");
    return 0;
}
