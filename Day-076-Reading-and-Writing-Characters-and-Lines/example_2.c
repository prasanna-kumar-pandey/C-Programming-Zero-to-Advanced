/* Day 076 · Reading and Writing Characters and Lines
 * A mini grep: print numbered lines containing a word
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>
#include <string.h>

int main(void)
{
    FILE *fp = fopen("log.txt", "w");
    if (!fp) return 1;
    fputs("08:00 feeder F1 normal\n09:15 feeder F2 OVERLOAD warning\n10:30 feeder F1 normal\n"
          "11:45 feeder F3 OVERLOAD trip\n12:00 maintenance done\n", fp);
    fclose(fp);

    const char *word = "OVERLOAD";
    fp = fopen("log.txt", "r");
    if (!fp) return 1;
    char line[200];
    int number = 0, matches = 0;
    while (fgets(line, sizeof line, fp)) {
        number++;
        if (strstr(line, word)) {
            printf("%3d: %s", number, line);
            matches++;
        }
    }
    fclose(fp);
    printf("%d of %d lines contain \"%s\"\n", matches, number, word);
    remove("log.txt");
    return 0;
}
