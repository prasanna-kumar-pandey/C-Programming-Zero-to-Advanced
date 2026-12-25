/* Day 065 · calloc, realloc and Growing Arrays
 * malloc vs. calloc and a safe realloc
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *c = calloc(5, sizeof *c);           /* all zeros */
    if (!c) return 1;
    printf("calloc:");
    for (int i = 0; i < 5; i++) printf(" %d", c[i]);
    printf("\n");

    for (int i = 0; i < 5; i++) c[i] = (i + 1) * 10;

    int *tmp = realloc(c, 8 * sizeof *c);    /* grow to 8 */
    if (tmp == NULL) {
        free(c);                             /* the old block is still ours */
        return 1;
    }
    c = tmp;
    for (int i = 5; i < 8; i++) c[i] = 0;    /* new elements are NOT initialized */
    printf("after realloc to 8:");
    for (int i = 0; i < 8; i++) printf(" %d", c[i]);
    printf("\n");

    tmp = realloc(c, 3 * sizeof *c);         /* shrink to 3 */
    if (tmp) c = tmp;
    printf("after shrinking to 3:");
    for (int i = 0; i < 3; i++) printf(" %d", c[i]);
    printf("\n");
    free(c);
    return 0;
}
