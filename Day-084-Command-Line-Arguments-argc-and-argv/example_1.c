/* Day 084 · Command-Line Arguments: argc and argv
 * Printing all arguments
 * Compile: gcc example_1.c -o example_1 -lm
 */
// Run: ./example_1 voltage 230 "power factor" 0.9
#include <stdio.h>

int main(int argc, char *argv[])
{
    printf("argc = %d\n", argc);
    for (int i = 0; i < argc; i++)
        printf("argv[%d] = \"%s\"\n", i, argv[i]);
    printf("argv[argc] is %s\n", argv[argc] == NULL ? "NULL" : "not NULL");
    return 0;
}
