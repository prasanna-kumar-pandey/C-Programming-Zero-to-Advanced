/* Day 086 · The Standard Library Toolbox: stdlib.h
 * abs, div, getenv and atexit
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>
#include <stdlib.h>

void goodbye(void)  { printf("atexit handler: saving logs... done\n"); }
void goodbye2(void) { printf("atexit handler 2 runs first (handlers run in reverse order)\n"); }

int main(void)
{
    atexit(goodbye);
    atexit(goodbye2);

    printf("abs(-17) = %d, llabs(-9000000000) = %lld\n", abs(-17), llabs(-9000000000LL));

    div_t d = div(47, 5);
    printf("47 / 5 -> quotient %d, remainder %d\n", d.quot, d.rem);

    const char *home = getenv("HOME");
    const char *missing = getenv("SURELY_NOT_SET_VARIABLE");
    printf("HOME is %s\n", home ? "set" : "not set");
    printf("SURELY_NOT_SET_VARIABLE is %s\n", missing ? missing : "(NULL)");

    printf("calling exit(EXIT_SUCCESS)...\n");
    exit(EXIT_SUCCESS);                     /* runs the atexit handlers */
}
