/* Day 056 · Pointers: Addresses, & and *
 * Pointers of different types and their sizes
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

int main(void)
{
    char c = 'Z';
    int i = 1000;
    double d = 3.75;

    char *pc = &c;
    int *pi = &i;
    double *pd = &d;

    printf("char  : value %c,  pointer size %zu, pointed-to size %zu\n", *pc, sizeof pc, sizeof *pc);
    printf("int   : value %d, pointer size %zu, pointed-to size %zu\n", *pi, sizeof pi, sizeof *pi);
    printf("double: value %.2f, pointer size %zu, pointed-to size %zu\n", *pd, sizeof pd, sizeof *pd);

    int *nothing = NULL;
    if (nothing == NULL)
        printf("nothing is NULL: never dereference it\n");
    return 0;
}
