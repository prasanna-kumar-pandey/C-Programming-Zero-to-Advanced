/* Day 091 · Undefined Behaviour and Common C Mistakes
 * Unspecified evaluation order and how to write it safely
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

int counter = 0;
int next(void) { return ++counter; }

int main(void)
{
    /* UNSPECIFIED: the two calls may happen in either order.
       printf("%d %d\n", next(), next());   could print "1 2" or "2 1" */
    int first = next();
    int second = next();
    printf("%d %d (order made explicit)\n", first, second);

    /* UNDEFINED: i modified and used without a sequence point.
       int i = 1; i = i++ + ++i;            never write this */
    int i = 1;
    int j = i + 1;      /* write what you mean in separate steps */
    i += 2;
    printf("i = %d, j = %d\n", i, j);

    /* IMPLEMENTATION-DEFINED: is plain char signed? */
    char c = (char)200;
    printf("(char)200 = %d on this system (char is %s)\n", c, c < 0 ? "signed" : "unsigned");
    return 0;
}
