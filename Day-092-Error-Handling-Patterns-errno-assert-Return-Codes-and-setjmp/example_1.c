/* Day 092 · Error Handling Patterns: errno, assert, Return Codes and setjmp
 * Status codes, output parameters and goto cleanup
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum { OK = 0, ERR_NULL, ERR_FORMAT, ERR_RANGE, ERR_MEMORY } Status;

const char *status_text(Status s)
{
    static const char *t[] = {"ok", "null input", "bad format", "out of range", "out of memory"};
    return t[s];
}

Status parse_voltage(const char *s, double *out)
{
    if (!s || !out) return ERR_NULL;
    char *end;
    double v = strtod(s, &end);
    if (end == s || *end != '\0') return ERR_FORMAT;
    if (v < 0 || v > 1000) return ERR_RANGE;
    *out = v;
    return OK;
}

Status build_report(const char *const inputs[], int n, char **report)
{
    Status st = OK;
    double *vals = malloc(n * sizeof *vals);
    char *text = malloc(256);
    if (!vals || !text) { st = ERR_MEMORY; goto cleanup; }

    double sum = 0;
    for (int i = 0; i < n; i++) {
        st = parse_voltage(inputs[i], &vals[i]);
        if (st != OK) goto cleanup;
        sum += vals[i];
    }
    snprintf(text, 256, "%d readings, average %.1f V", n, sum / n);
    *report = text;
    text = NULL;                      /* ownership passed to the caller */

cleanup:
    free(vals);
    free(text);
    return st;
}

int main(void)
{
    const char *good[] = {"230.5", "229.0", "231.5"};
    const char *bad[] = {"230.5", "23O", "231.5"};
    char *report = NULL;

    Status s = build_report(good, 3, &report);
    printf("good data: %s -> %s\n", status_text(s), s == OK ? report : "-");
    free(report);
    report = NULL;

    s = build_report(bad, 3, &report);
    printf("bad data : %s\n", status_text(s));
    return s == OK ? EXIT_SUCCESS : EXIT_FAILURE;
}
// Exit: 1
