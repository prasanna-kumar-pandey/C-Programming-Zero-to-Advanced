/* Day 004 · How a C Program is Built: Preprocessing, Compiling, Assembling, Linking
 * Conditional compilation chooses code before compiling
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

#define DEBUG 1

int main(void)
{
    int voltage = 230;
#if DEBUG
    printf("[debug] voltage variable = %d\n", voltage);
#endif

#ifdef _WIN32
    printf("Built for Windows\n");
#elif defined(__linux__)
    printf("Built for Linux\n");
#elif defined(__APPLE__)
    printf("Built for macOS\n");
#else
    printf("Built for another system\n");
#endif
    return 0;
}
