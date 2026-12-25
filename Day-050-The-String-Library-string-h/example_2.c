/* Day 050 · The String Library: string.h
 * Searching: strchr, strrchr, strstr and strtok
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    const char *path = "/home/student/projects/microgrid/report.pdf";
    const char *slash = strrchr(path, '/');             /* last '/' */
    const char *dot = strrchr(path, '.');
    printf("file name: %s, extension: %s\n", slash + 1, dot + 1);

    const char *email = "prasanna@example.com";
    const char *at = strchr(email, '@');
    if (at)
        printf("user: %.*s, domain: %s\n", (int)(at - email), email, at + 1);

    const char *text = "Solar, wind and hydro are renewable sources.";
    const char *found = strstr(text, "wind");
    if (found)
        printf("\"wind\" found at position %d\n", (int)(found - text));

    char csv[] = "230.1,229.8,231.4,228.9";               /* strtok changes the string */
    double sum = 0;
    int n = 0;
    for (char *tok = strtok(csv, ","); tok != NULL; tok = strtok(NULL, ",")) {
        printf("token %d: %s\n", ++n, tok);
        sum += atof(tok);
    }
    printf("average voltage = %.2f\n", sum / n);
    return 0;
}
