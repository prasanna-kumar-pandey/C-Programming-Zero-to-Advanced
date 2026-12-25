/* Day 081 · Practice Day: Processing a CSV Data File
 * Monthly energy report from a CSV file
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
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
