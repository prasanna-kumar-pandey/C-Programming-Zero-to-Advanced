# Day 066 · Dynamic 2D Arrays and Arrays of Strings

_Dynamic Memory_

## Three ways to make a dynamic matrix
**1. Array of row pointers** (rows can even have different lengths)
```c
double **m = malloc(rows * sizeof *m);
for (i = 0; i < rows; i++) m[i] = malloc(cols * sizeof *m[i]);
// use m[i][j]; free each row, then m
```
**2. One block, manual indexing** (fastest, one malloc/free)
```c
double *m = malloc(rows * cols * sizeof *m);
m[i * cols + j] = 1.0;
```
**3. Pointer to VLA rows** (C99, one block with `m[i][j]` syntax)
```c
double (*m)[cols] = malloc(rows * sizeof *m);
```

## Freeing
Free in the **reverse** order of allocation: every row first, then the array of pointers. If an allocation fails half way, free what was already allocated.

## Dynamic array of strings
`char **words` — an array of `char *`, each pointing to a malloc'ed string. This is the same shape as `argv`.

## Examples

### Example 1: Matrix with an array of row pointers  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <stdlib.h>

double **matrix_new(int rows, int cols)
{
    double **m = malloc(rows * sizeof *m);
    if (!m) return NULL;
    for (int i = 0; i < rows; i++) {
        m[i] = calloc(cols, sizeof *m[i]);
        if (!m[i]) {                        /* clean up what was allocated so far */
            while (--i >= 0) free(m[i]);
            free(m);
            return NULL;
        }
    }
    return m;
}

void matrix_free(double **m, int rows)
{
    for (int i = 0; i < rows; i++) free(m[i]);
    free(m);
}

int main(void)
{
    int r = 3, c = 4;
    double **m = matrix_new(r, c);
    if (!m) return 1;
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            m[i][j] = (i + 1) * 10 + j;
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) printf("%6.1f", m[i][j]);
        printf("\n");
    }
    matrix_free(m, r);
    return 0;
}
```

### Example 2: One contiguous block: flat indexing and the VLA-pointer trick  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int rows = 3, cols = 5;

    int *flat = malloc(rows * cols * sizeof *flat);       /* method 2 */
    if (!flat) return 1;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            flat[i * cols + j] = i * j;
    printf("flat[2][4] = %d\n", flat[2 * cols + 4]);
    free(flat);

    int (*grid)[cols] = malloc(rows * sizeof *grid);      /* method 3: pointer to rows of 'cols' ints */
    if (!grid) return 1;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            grid[i][j] = i + j;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) printf("%3d", grid[i][j]);
        printf("\n");
    }
    free(grid);                                           /* a single free */
    return 0;
}
```

### Example 3: A dynamic list of words read from input  ([`example_3.c`](example_3.c))

```c
// Input: voltage current resistance power energy frequency
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    char **words = NULL;
    int count = 0, capacity = 0;
    char buf[64];

    while (scanf("%63s", buf) == 1) {
        if (count == capacity) {
            capacity = capacity ? capacity * 2 : 2;
            char **tmp = realloc(words, capacity * sizeof *tmp);
            if (!tmp) break;
            words = tmp;
        }
        words[count] = malloc(strlen(buf) + 1);       /* exact size for each word */
        if (!words[count]) break;
        strcpy(words[count], buf);
        count++;
    }

    int longest = 0;
    for (int i = 1; i < count; i++)
        if (strlen(words[i]) > strlen(words[longest])) longest = i;
    printf("%d words, the longest is \"%s\"\n", count, words[longest]);

    for (int i = 0; i < count; i++) free(words[i]);   /* free each string ... */
    free(words);                                      /* ... then the array of pointers */
    return 0;
}
```

## Practice

1. Read the size of a matrix, allocate it dynamically, read it and print its transpose (also dynamic).
2. Create a triangular (jagged) array where row i has i + 1 elements and store Pascal's triangle in it.
3. Write `void free_words(char **w, int n)`.
4. Multiply two dynamically allocated matrices.

---

[⬅ Day 065](../Day-065-calloc-realloc-and-Growing-Arrays/README.md) · [🏠 Home](../README.md) · [Day 067 ➡](../Day-067-Memory-Layout-Memory-Leaks-and-Debugging-Memory-Errors/README.md)
