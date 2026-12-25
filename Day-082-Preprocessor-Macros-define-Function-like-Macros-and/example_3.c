/* Day 082 · Preprocessor Macros: #define, Function-like Macros, # and ##
 * A logging macro with file, line and variadic arguments
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

#define LOG_INFO(...)  log_msg("INFO", __FILE__, __LINE__, __VA_ARGS__)
#define LOG_ERROR(...) log_msg("ERROR", __FILE__, __LINE__, __VA_ARGS__)

#include <stdarg.h>
void log_msg(const char *level, const char *file, int line, const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    printf("[%-5s] %s:%d: ", level, file, line);
    vprintf(fmt, args);
    printf("\n");
    va_end(args);
}

#define ARRAY_LEN(a) (sizeof(a) / sizeof((a)[0]))

int main(void)
{
    double load[] = {12.5, 18.0, 22.4, 9.8};
    LOG_INFO("program started with %zu readings", ARRAY_LEN(load));
    for (size_t i = 0; i < ARRAY_LEN(load); i++)
        if (load[i] > 20)
            LOG_ERROR("reading %zu is too high: %.1f kW", i, load[i]);
    LOG_INFO("done");
    return 0;
}
