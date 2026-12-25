/* Day 077 · Formatted File I/O: fprintf and fscanf
 * Robust reading: fgets + sscanf and skipping bad lines
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

int main(void)
{
    FILE *fp = fopen("meters.txt", "w");
    if (!fp) return 1;
    fputs("# meter units rate\n", fp);
    fputs("M101 245 6.5\n", fp);
    fputs("M102 abc 6.5\n", fp);       /* bad line */
    fputs("M103 180 6.5\n", fp);
    fputs("\n", fp);                   /* empty line */
    fputs("M104 410 7.0\n", fp);
    fclose(fp);

    fp = fopen("meters.txt", "r");
    if (!fp) return 1;
    char line[100], id[10];
    int units, line_no = 0;
    double rate, total = 0;
    while (fgets(line, sizeof line, fp)) {
        line_no++;
        if (line[0] == '#' || line[0] == '\n') continue;     /* comment or empty */
        if (sscanf(line, "%9s %d %lf", id, &units, &rate) != 3) {
            fprintf(stderr, "line %d skipped: bad format\n", line_no);
            continue;
        }
        printf("%s: %d units x Rs %.2f = Rs %.2f\n", id, units, rate, units * rate);
        total += units * rate;
    }
    fclose(fp);
    printf("total billed: Rs %.2f\n", total);
    remove("meters.txt");
    return 0;
}
