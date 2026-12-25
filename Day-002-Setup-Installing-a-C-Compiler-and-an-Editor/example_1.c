/* Day 002 · Setup: Installing a C Compiler and an Editor
 * Check that your setup works
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

int main(void)
{
    printf("Compiler works!\n");
#ifdef __GNUC__
    printf("Compiled with GCC/Clang version %d.%d\n", __GNUC__, __GNUC_MINOR__);
#endif
    printf("C standard: %ld\n", __STDC_VERSION__);
    printf("Compiled on %s at %s\n", __DATE__, __TIME__);
    return 0;
}
