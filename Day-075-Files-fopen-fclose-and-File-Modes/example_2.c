/* Day 075 · Files: fopen, fclose and File Modes
 * Append mode: a growing log file
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>
#include <time.h>

void log_event(const char *message)
{
    FILE *fp = fopen("events.log", "a");     /* create if missing, keep old lines */
    if (!fp) { perror("events.log"); return; }
    time_t now = time(NULL);
    char stamp[32];
    strftime(stamp, sizeof stamp, "%Y-%m-%d %H:%M:%S", localtime(&now));
    fprintf(fp, "[%s] %s\n", stamp, message);
    fclose(fp);
}

int main(void)
{
    remove("events.log");                      /* start fresh for this demo */
    log_event("system started");
    log_event("breaker CB-3 tripped");
    log_event("breaker CB-3 reset");

    FILE *fp = fopen("events.log", "r");
    if (!fp) return 1;
    int c, lines = 0;
    while ((c = fgetc(fp)) != EOF)
        if (c == '\n') lines++;
    fclose(fp);
    printf("events.log has %d lines\n", lines);
    remove("events.log");
    return 0;
}
