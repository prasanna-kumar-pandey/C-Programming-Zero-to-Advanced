/* Day 064 · Dynamic Memory: malloc and free
 * Stack memory vs. heap memory
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <stdlib.h>

int global_counter = 0;              /* data segment */

int main(void)
{
    int local = 5;                    /* stack */
    int *heap = malloc(sizeof *heap); /* heap */
    if (!heap) return 1;
    *heap = 10;

    printf("address of a function (code) : %p\n", (void *)main);
    printf("address of a global (data)   : %p\n", (void *)&global_counter);
    printf("address on the heap          : %p\n", (void *)heap);
    printf("address on the stack         : %p\n", (void *)&local);

    /* A big array should go on the heap, not the stack */
    size_t big = 50 * 1000 * 1000;   /* 50 million bytes */
    char *buffer = malloc(big);
    if (buffer) {
        buffer[big - 1] = 'x';
        printf("allocated %zu MB on the heap without problems\n", big / 1000000);
        free(buffer);
    }
    free(heap);
    return 0;
}
