/* Day 017 · Operator Precedence and Associativity
 * The bitwise-vs-comparison trap
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

// WARNING EXPECTED: gcc -Wall says "suggest parentheses around comparison in operand of '&'".
int main(void)
{
    int x = 6;      /* even */

    /* Wrong: == binds tighter than &, so this is x & (1 == 0) = x & 0 = 0 */
    if (x & 1 == 0)
        printf("wrong version says: even\n");
    else
        printf("wrong version says: odd   <- incorrect!\n");

    /* Right */
    if ((x & 1) == 0)
        printf("right version says: even\n");

    int flags = 4;                   /* bit 2 is set */
    printf("flags & 4 != 0   = %d (means flags & (4 != 0) = flags & 1)\n", flags & 4 != 0);
    printf("(flags & 4) != 0 = %d\n", (flags & 4) != 0);
    return 0;
}
