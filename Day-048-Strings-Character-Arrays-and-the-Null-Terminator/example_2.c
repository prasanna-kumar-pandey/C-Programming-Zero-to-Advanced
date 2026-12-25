/* Day 048 · Strings: Character Arrays and the Null Terminator
 * Different ways to create strings
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

int main(void)
{
    char a[10] = {'C', 'o', 'd', 'e', '\0'};   /* manual terminator */
    char b[10] = "Code";                       /* rest of the array is filled with '\0' */
    char c[] = "Code";                         /* exact size 5 */
    const char *d = "Code";                    /* pointer to a read-only literal */
    char e[4] = {'C', 'o', 'd', 'e'};          /* NO terminator: not a string! */

    printf("a = %s, b = %s, c = %s, d = %s\n", a, b, c, d);
    printf("sizeof a = %zu, sizeof c = %zu, sizeof d = %zu (pointer)\n", sizeof a, sizeof c, sizeof d);
    printf("e printed safely with a length limit: %.4s\n", e);  /* never use plain %s on e */
    printf("'A' takes %zu byte(s) as a char, \"A\" takes %zu bytes\n", sizeof(char), sizeof "A");
    return 0;
}
