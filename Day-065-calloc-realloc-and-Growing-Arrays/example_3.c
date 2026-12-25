/* Day 065 · calloc, realloc and Growing Arrays
 * A reusable dynamic array module
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
    size_t size;
    size_t capacity;
} IntVec;

int vec_push(IntVec *v, int x)
{
    if (v->size == v->capacity) {
        size_t cap = v->capacity ? v->capacity * 2 : 4;
        int *tmp = realloc(v->data, cap * sizeof *tmp);
        if (!tmp) return 0;
        v->data = tmp;
        v->capacity = cap;
    }
    v->data[v->size++] = x;
    return 1;
}

void vec_free(IntVec *v)
{
    free(v->data);
    v->data = NULL;
    v->size = v->capacity = 0;
}

int main(void)
{
    IntVec primes = {NULL, 0, 0};
    for (int n = 2; primes.size < 25; n++) {
        int is_prime = 1;
        for (size_t i = 0; i < primes.size && primes.data[i] * primes.data[i] <= n; i++)
            if (n % primes.data[i] == 0) { is_prime = 0; break; }
        if (is_prime && !vec_push(&primes, n)) break;
    }
    printf("%zu primes (capacity %zu):", primes.size, primes.capacity);
    for (size_t i = 0; i < primes.size; i++) printf(" %d", primes.data[i]);
    printf("\n");
    vec_free(&primes);
    return 0;
}
