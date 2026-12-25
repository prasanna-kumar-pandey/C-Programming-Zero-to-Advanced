/* Day 068 · Structures: Grouping Related Data
 * Reading a structure from input, copying and comparing
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
// Input: 101 Kavya 87.5
#include <stdio.h>
#include <string.h>

struct Reading {
    int meter_id;
    char area[20];
    double kwh;
};

int same_reading(struct Reading a, struct Reading b)    /* no == for structs */
{
    return a.meter_id == b.meter_id && strcmp(a.area, b.area) == 0 && a.kwh == b.kwh;
}

int main(void)
{
    struct Reading r;
    printf("Meter id, area, kWh: ");
    if (scanf("%d %19s %lf", &r.meter_id, r.area, &r.kwh) != 3) return 1;

    struct Reading backup = r;                 /* whole struct copied, including the array */
    r.kwh = 90.0;
    printf("\ncurrent: %d %s %.1f kWh\n", r.meter_id, r.area, r.kwh);
    printf("backup : %d %s %.1f kWh\n", backup.meter_id, backup.area, backup.kwh);
    printf("same? %s\n", same_reading(r, backup) ? "yes" : "no");
    return 0;
}
