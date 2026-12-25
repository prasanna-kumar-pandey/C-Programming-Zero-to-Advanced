/* Day 077 · Formatted File I/O: fprintf and fscanf
 * Generating a report file from data
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <math.h>

int main(void)
{
    FILE *fp = fopen("sine_table.txt", "w");
    if (!fp) { perror("sine_table.txt"); return 1; }

    const double PI = acos(-1.0);
    fprintf(fp, "%6s %10s %10s\n", "deg", "sin", "cos");
    for (int deg = 0; deg <= 90; deg += 15)
        fprintf(fp, "%6d %10.6f %10.6f\n", deg, sin(deg * PI / 180), cos(deg * PI / 180));
    fclose(fp);

    fp = fopen("sine_table.txt", "r");
    if (!fp) return 1;
    char line[80];
    while (fgets(line, sizeof line, fp)) fputs(line, stdout);
    fclose(fp);
    remove("sine_table.txt");
    return 0;
}
