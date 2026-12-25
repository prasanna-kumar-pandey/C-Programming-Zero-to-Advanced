# Day 081 · Practice Day: Processing a CSV Data File

_File Handling_

## CSV files
**CSV (comma-separated values)** is the simplest table format: one record per line, fields separated by commas, often with a header line. Excel, Google Sheets, Python (pandas), MATLAB and databases all read and write CSV.

## Steps to process a CSV in C
1. Open the file and skip the header.
2. Read each line with `fgets`, remove `'\n'` (and `'\r'` for Windows files).
3. Split it into fields (`strtok`, `sscanf` with `%[^,]`, or manual parsing).
4. Convert numeric fields (`strtod`, `strtol`) and validate them.
5. Store the records (array of structs) or compute results on the fly.
6. Write a summary or a new CSV file.

Limitations of the simple approach: fields containing commas inside quotes ("Kumar, P") need a real CSV parser (track whether you are inside quotes). `strtok` also merges empty fields.

## Examples

### Example 1: Monthly energy report from a CSV file  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { char date[11]; char building[20]; double kwh; double peak_kw; } Row;

int main(void)
{
    FILE *fp = fopen("energy.csv", "w");
    if (!fp) return 1;
    fputs("date,building,kwh,peak_kw\n"
          "2025-11-01,Hostel,1820.5,145.2\n"
          "2025-11-01,Academic,2410.0,260.8\n"
          "2025-11-01,Workshop,960.2,120.4\n"
          "2025-11-02,Hostel,1795.0,150.9\n"
          "2025-11-02,Academic,2380.4,255.0\n"
          "2025-11-02,Workshop,1010.7,131.6\n", fp);
    fclose(fp);

    Row rows[100];
    int n = 0;
    fp = fopen("energy.csv", "r");
    if (!fp) return 1;
    char line[200];
    fgets(line, sizeof line, fp);                            /* skip the header */
    while (n < 100 && fgets(line, sizeof line, fp)) {
        line[strcspn(line, "\r\n")] = '\0';
        if (sscanf(line, "%10[^,],%19[^,],%lf,%lf", rows[n].date, rows[n].building, &rows[n].kwh, &rows[n].peak_kw) == 4)
            n++;
    }
    fclose(fp);

    const char *names[3] = {"Hostel", "Academic", "Workshop"};
    FILE *out = fopen("summary.csv", "w");
    if (!out) return 1;
    fprintf(out, "building,total_kwh,max_peak_kw\n");
    printf("%-10s %12s %12s\n", "Building", "Total kWh", "Max peak kW");
    for (int b = 0; b < 3; b++) {
        double total = 0, peak = 0;
        for (int i = 0; i < n; i++)
            if (strcmp(rows[i].building, names[b]) == 0) {
                total += rows[i].kwh;
                if (rows[i].peak_kw > peak) peak = rows[i].peak_kw;
            }
        printf("%-10s %12.1f %12.1f\n", names[b], total, peak);
        fprintf(out, "%s,%.1f,%.1f\n", names[b], total, peak);
    }
    fclose(out);
    printf("%d rows read, summary.csv written\n", n);
    remove("energy.csv");
    remove("summary.csv");
    return 0;
}
```

### Example 2: A small CSV parser that handles quoted fields  ([`example_2.c`](example_2.c))

```c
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
```

## Practice

1. Read a CSV of students (name, maths, physics, chemistry) and write a CSV with total and grade added.
2. Find the day with the highest total consumption in the energy CSV.
3. Convert a CSV file into a neatly aligned text table.
4. Count the rows where any numeric field is missing or invalid, and print their line numbers.

---

[⬅ Day 080](../Day-080-File-Error-Handling-and-Command-Line-File-Tools/README.md) · [🏠 Home](../README.md) · [Day 082 ➡](../Day-082-Preprocessor-Macros-define-Function-like-Macros-and/README.md)
