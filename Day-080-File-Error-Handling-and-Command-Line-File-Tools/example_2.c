/* Day 080 · File Error Handling and Command-Line File Tools
 * A filter program: reads stdin, writes stdout (use with < and >)
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
// Input: temperature,25.5
// Input: humidity,61
// Input: voltage,230.2
// Usage: ./example_2 < sensors.csv > report.txt
#include <stdio.h>
#include <string.h>

int main(void)
{
    char line[128];
    int n = 0;
    while (fgets(line, sizeof line, stdin)) {
        line[strcspn(line, "\r\n")] = '\0';
        char *comma = strchr(line, ',');
        if (!comma) {
            fprintf(stderr, "skipping line without a comma: %s\n", line);
            continue;
        }
        *comma = '\0';
        printf("%-12s : %s\n", line, comma + 1);
        n++;
    }
    fprintf(stderr, "%d records processed\n", n);    /* status messages go to stderr */
    return 0;
}
