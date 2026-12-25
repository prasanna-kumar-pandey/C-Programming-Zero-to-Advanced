/* Day 087 · Date and Time: time.h
 * Current date and time, formatted
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>
#include <time.h>

int main(void)
{
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char buf[100];

    printf("seconds since 1970: %lld\n", (long long)now);
    printf("today: %02d/%02d/%d (day %d of the year)\n", t->tm_mday, t->tm_mon + 1, t->tm_year + 1900, t->tm_yday + 1);

    strftime(buf, sizeof buf, "%A, %d %B %Y, %H:%M:%S", t);
    printf("strftime: %s\n", buf);
    strftime(buf, sizeof buf, "%Y-%m-%d_%H%M%S", t);
    printf("timestamp for a file name: log_%s.txt\n", buf);
    return 0;
}
