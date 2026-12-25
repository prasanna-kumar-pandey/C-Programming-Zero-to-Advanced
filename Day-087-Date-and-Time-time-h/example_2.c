/* Day 087 · Date and Time: time.h
 * Date arithmetic: days between dates and adding days
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>
#include <time.h>

time_t make_date(int day, int month, int year)
{
    struct tm t = {0};
    t.tm_mday = day;
    t.tm_mon = month - 1;
    t.tm_year = year - 1900;
    t.tm_hour = 12;                 /* noon avoids daylight-saving surprises */
    return mktime(&t);
}

int main(void)
{
    time_t start = make_date(1, 8, 2023);       /* admission */
    time_t end = make_date(31, 5, 2027);        /* graduation */
    printf("days at college: %.0f\n", difftime(end, start) / 86400);

    struct tm due = {0};
    due.tm_mday = 26 + 45;                      /* 45 days after 26 Nov 2025: mktime normalizes it */
    due.tm_mon = 10;
    due.tm_year = 2025 - 1900;
    due.tm_hour = 12;
    mktime(&due);
    char buf[40];
    strftime(buf, sizeof buf, "%d %B %Y (%A)", &due);
    printf("bill due 45 days after 26 Nov 2025: %s\n", buf);

    const char *days[] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
    time_t d = make_date(15, 8, 1947);
    printf("15 August 1947 was a %s\n", days[localtime(&d)->tm_wday]);
    return 0;
}
