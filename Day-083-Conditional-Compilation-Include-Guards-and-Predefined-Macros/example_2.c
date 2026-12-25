/* Day 083 · Conditional Compilation, Include Guards and Predefined Macros
 * Platform detection and predefined macros
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

#if defined(_WIN32)
    #define PLATFORM "Windows"
    #define PATH_SEP '\\'
#elif defined(__APPLE__)
    #define PLATFORM "macOS"
    #define PATH_SEP '/'
#elif defined(__linux__)
    #define PLATFORM "Linux"
    #define PATH_SEP '/'
#else
    #define PLATFORM "unknown"
    #define PATH_SEP '/'
#endif

#if __STDC_VERSION__ < 199901L
#error "This program needs C99 or newer"
#endif

void where_am_i(void)
{
    printf("in function %s, file %s, line %d\n", __func__, __FILE__, __LINE__);
}

int main(void)
{
    printf("platform: %s, path separator: %c\n", PLATFORM, PATH_SEP);
    printf("C standard: %ld\n", __STDC_VERSION__);
#ifdef __clang__
    printf("compiler: clang %d.%d\n", __clang_major__, __clang_minor__);
#elif defined(__GNUC__)
    printf("compiler: gcc %d.%d\n", __GNUC__, __GNUC_MINOR__);
#elif defined(_MSC_VER)
    printf("compiler: MSVC %d\n", _MSC_VER);
#endif
    where_am_i();

#if 0
    printf("this block is switched off: a clean way to disable code\n");
#endif
    return 0;
}
