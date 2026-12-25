/* Day 081 · Practice Day: Processing a CSV Data File
 * A small CSV parser that handles quoted fields
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>
#include <string.h>

/* Splits one CSV line into fields; supports "quoted, fields". Returns the number of fields. */
int parse_csv_line(const char *line, char fields[][64], int max_fields)
{
    int count = 0, k = 0, in_quotes = 0;
    for (const char *p = line; ; p++) {
        char c = *p;
        if (in_quotes) {
            if (c == '"' && p[1] == '"') { if (k < 63) fields[count][k++] = '"'; p++; }
            else if (c == '"') in_quotes = 0;
            else if (c == '\0') break;
            else if (k < 63) fields[count][k++] = c;
        } else if (c == '"') {
            in_quotes = 1;
        } else if (c == ',' || c == '\0' || c == '\n') {
            fields[count][k] = '\0';
            count++;
            k = 0;
            if (c != ',' || count == max_fields) break;
        } else if (k < 63) {
            fields[count][k++] = c;
        }
    }
    return count;
}

int main(void)
{
    const char *lines[] = {
        "101,\"Pandey, Prasanna\",EE,8.7",
        "102,Asha,CSE,9.1",
        "103,\"The \"\"Best\"\" Coder\",ECE,",
    };
    for (int i = 0; i < 3; i++) {
        char f[8][64];
        int n = parse_csv_line(lines[i], f, 8);
        printf("%d fields:", n);
        for (int j = 0; j < n; j++) printf(" [%s]", f[j]);
        printf("\n");
    }
    return 0;
}
