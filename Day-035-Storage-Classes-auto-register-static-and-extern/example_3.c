/* Day 035 · Storage Classes: auto, register, static and extern
 * static functions and variables hide details
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

/* A tiny "module": only get_next_token() is meant to be used from outside.
   In a multi-file program, 'static' keeps the helpers invisible to other files. */
static int token_counter = 0;

static int checksum(int value)
{
    return (value * 31 + 7) % 97;
}

int get_next_token(void)
{
    token_counter++;
    return token_counter * 100 + checksum(token_counter);
}

int main(void)
{
    for (int i = 0; i < 4; i++)
        printf("token %d: %d\n", i + 1, get_next_token());
    return 0;
}
