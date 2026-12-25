/* Day 082 · Preprocessor Macros: #define, Function-like Macros, # and ##
 * Function-like macros and their pitfalls
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

#define SQUARE_BAD(x) x * x
#define SQUARE(x) ((x) * (x))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

static inline int max_int(int a, int b) { return a > b ? a : b; }

int main(void)
{
    printf("SQUARE_BAD(2 + 3) = %d (2 + 3 * 2 + 3)\n", SQUARE_BAD(2 + 3));
    printf("SQUARE(2 + 3)     = %d\n", SQUARE(2 + 3));
    printf("MAX(4.5, 2)       = %.1f (works for any type)\n", MAX(4.5, 2));

    int i = 5, j = 3;
    int m = MAX(i++, j);          /* i++ is evaluated twice: once in the test, once in the result */
    printf("MAX(i++, j) = %d, and i is now %d (incremented twice!)\n", m, i);

    i = 5;
    m = max_int(i++, j);          /* a function evaluates each argument once */
    printf("max_int(i++, j) = %d, and i is now %d\n", m, i);
    return 0;
}
