/* Day 083 · Conditional Compilation, Include Guards and Predefined Macros
 * Feature switches: one source, two builds
 */
// Compile: gcc example_3.c -o example_3 -lm
// Run: ./example_3
// Try also: gcc -DUSE_FLOAT example_3.c -o example_3 -lm
#include <stdio.h>
#include <math.h>

#ifdef USE_FLOAT
typedef float real;
#define REAL_NAME "float"
#define SQRT sqrtf
#else
typedef double real;
#define REAL_NAME "double"
#define SQRT sqrt
#endif

_Static_assert(sizeof(real) >= 4, "real must be at least 32 bits");

int main(void)
{
    real x = 2;
    printf("type %s (%zu bytes): sqrt(2) = %.15f\n", REAL_NAME, sizeof x, (double)SQRT(x));
    return 0;
}
