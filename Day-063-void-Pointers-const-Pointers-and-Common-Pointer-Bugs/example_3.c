/* Day 063 · void Pointers, const Pointers and Common Pointer Bugs
 * Avoiding wild, NULL and dangling pointers
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <stdlib.h>

int *find(int *a, int n, int key)
{
    for (int i = 0; i < n; i++)
        if (a[i] == key) return &a[i];
    return NULL;                       /* "not found" */
}

int main(void)
{
    int *p = NULL;                      /* initialized: never wild */

    int a[] = {4, 8, 15, 16, 23, 42};
    p = find(a, 6, 99);
    if (p == NULL)                      /* always check before dereferencing */
        printf("99 not found\n");
    p = find(a, 6, 23);
    if (p != NULL)
        printf("found %d at index %td\n", *p, p - a);

    int *heap = malloc(sizeof *heap);
    if (heap == NULL) return 1;
    *heap = 7;
    printf("heap value = %d\n", *heap);
    free(heap);
    heap = NULL;                        /* no dangling pointer, and free(NULL) is harmless */
    free(heap);
    printf("pointer set to NULL after free\n");
    return 0;
}
