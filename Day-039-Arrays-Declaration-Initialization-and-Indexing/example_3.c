/* Day 039 · Arrays: Declaration, Initialization and Indexing
 * Days in each month and a frequency table
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

int main(void)
{
    const char *names[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                             "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    int total = 0;
    for (int m = 0; m < 12; m++)
        total += days[m];
    printf("Days in a year: %d. Month 7 is %s with %d days.\n", total, names[6], days[6]);

    /* Count how often each dice face appears */
    int rolls[] = {3, 6, 2, 3, 5, 6, 6, 1, 4, 3, 2, 6};
    int count[7] = {0};                     /* index 1..6 used */
    for (int i = 0; i < 12; i++)
        count[rolls[i]]++;                  /* the value is used as an index */
    for (int face = 1; face <= 6; face++)
        printf("Face %d: %d times\n", face, count[face]);
    return 0;
}
