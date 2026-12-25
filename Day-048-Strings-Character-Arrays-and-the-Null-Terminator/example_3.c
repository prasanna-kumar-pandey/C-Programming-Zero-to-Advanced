/* Day 048 · Strings: Character Arrays and the Null Terminator
 * Walking through a string until '\0'
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

int main(void)
{
    char msg[] = "Power to the people";
    int length = 0, spaces = 0;

    for (int i = 0; msg[i] != '\0'; i++) {    /* the classic string loop */
        length++;
        if (msg[i] == ' ') spaces++;
    }
    printf("\"%s\" has %d characters and %d spaces\n", msg, length, spaces);

    printf("Every other character: ");
    for (int i = 0; i < length; i += 2)        /* NOT "msg[i]; i += 2": stepping by 2 could jump over the '\0' */
        putchar(msg[i]);
    putchar('\n');

    printf("Backwards: ");
    for (int i = length - 1; i >= 0; i--)
        putchar(msg[i]);
    putchar('\n');
    return 0;
}
