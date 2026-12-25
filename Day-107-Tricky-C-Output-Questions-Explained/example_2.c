/* Day 107 · Tricky C Output Questions Explained
 * More questions: loops, pointers and strings
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
// Note: clang warns about "WORLD" + 3 on purpose (it looks like string appending, but it is pointer arithmetic).
#include <stdio.h>

int main(void)
{
    /* Q16: semicolon after for */
    int i;
    for (i = 0; i < 3; i++);
    printf("Q16: %d\n", i);                                   /* 3 (empty loop body) */

    /* Q17: loop with a char counter */
    int count = 0;
    for (unsigned char ch = 250; ch != 4; ch++) count++;
    printf("Q17: %d\n", count);                               /* 10 (wraps 255 -> 0) */

    /* Q18: array name vs &array */
    int a[5];
    printf("Q18: %td %td\n", (a + 1) - a, (char *)(&a + 1) - (char *)a);   /* 1 20 */

    /* Q19: string literal indexing */
    printf("Q19: %c %c\n", "HELLO"[1], *("WORLD" + 3));       /* E L */

    /* Q20: nested printf */
    printf("Q20: %d\n", printf("ab"));                        /* abQ20: 2  (the inner printf runs first) */

    /* Q21: shadowing in a block */
    int v = 1;
    { int v = 2; v++; (void)v; }
    printf("Q21: %d\n", v);                                   /* 1 */

    /* Q22: while with post-decrement */
    int k = 3;
    while (k--) printf("Q22: k=%d\n", k);                     /* 2, 1, 0 */
    printf("Q22: after the loop k = %d\n", k);                /* -1 */

    /* Q23: float precision */
    float fl = 0.1f;
    printf("Q23: %s\n", fl == 0.1 ? "equal" : "not equal");   /* not equal: 0.1f is a float, 0.1 a double */

    /* Q24: character constants are ints in C */
    printf("Q24: %zu %zu\n", sizeof('A'), sizeof(char));      /* 4 1 */
    return 0;
}
