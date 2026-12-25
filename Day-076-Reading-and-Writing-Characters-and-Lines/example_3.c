/* Day 076 · Reading and Writing Characters and Lines
 * Why while(!feof(fp)) is wrong
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

int main(void)
{
    FILE *fp = fopen("three.txt", "w");
    if (!fp) return 1;
    fputs("one\ntwo\nthree\n", fp);
    fclose(fp);

    char line[50] = "";
    fp = fopen("three.txt", "r");
    if (!fp) return 1;
    printf("Wrong loop:\n");
    while (!feof(fp)) {                       /* feof is only true AFTER a failed read */
        fgets(line, sizeof line, fp);         /* last time it fails, line keeps "three" */
        printf("  got: %s", line);
    }
    fclose(fp);

    fp = fopen("three.txt", "r");
    if (!fp) return 1;
    printf("Right loop:\n");
    while (fgets(line, sizeof line, fp) != NULL)
        printf("  got: %s", line);
    fclose(fp);
    remove("three.txt");
    return 0;
}
