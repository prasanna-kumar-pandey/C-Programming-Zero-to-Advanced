/* Day 085 · Variadic Functions: stdarg.h
 * Your own printf-style function with vsnprintf
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>
#include <stdarg.h>
#include <time.h>

/* The attribute lets gcc check the format string like it does for printf */
__attribute__((format(printf, 2, 3)))
void report(FILE *out, const char *fmt, ...)
{
    char message[200];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(message, sizeof message, fmt, ap);     /* format into a buffer safely */
    va_end(ap);
    fprintf(out, "[REPORT] %s\n", message);
}

int main(void)
{
    report(stdout, "meter %s read %d units", "EM-07", 342);
    report(stdout, "power factor %.2f, frequency %.1f Hz", 0.93, 49.98);
    report(stdout, "no arguments at all");
    return 0;
}
