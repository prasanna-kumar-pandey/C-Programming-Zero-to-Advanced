/* Day 078 · Binary Files: fwrite and fread
 * Appending records and reading them one by one
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <string.h>

typedef struct { int day; double kwh_generated; double kwh_used; } DailyEnergy;

void add_day(const char *file, int day, double gen, double used)
{
    FILE *fp = fopen(file, "ab");                 /* append in binary */
    if (!fp) return;
    DailyEnergy d = {day, gen, used};
    fwrite(&d, sizeof d, 1, fp);
    fclose(fp);
}

int main(void)
{
    const char *file = "solar.dat";
    remove(file);
    add_day(file, 1, 18.4, 14.2);
    add_day(file, 2, 21.0, 15.8);
    add_day(file, 3, 9.6, 16.1);
    add_day(file, 4, 19.9, 13.5);

    FILE *fp = fopen(file, "rb");
    if (!fp) return 1;
    DailyEnergy d;
    double net = 0;
    int days = 0;
    while (fread(&d, sizeof d, 1, fp) == 1) {
        days++;
        double surplus = d.kwh_generated - d.kwh_used;
        net += surplus;
        printf("day %d: generated %5.1f, used %5.1f, %s %.1f kWh\n", d.day, d.kwh_generated, d.kwh_used,
               surplus >= 0 ? "exported" : "imported", surplus >= 0 ? surplus : -surplus);
    }
    fclose(fp);
    printf("net export over %d days: %.1f kWh\n", days, net);
    remove(file);
    return 0;
}
