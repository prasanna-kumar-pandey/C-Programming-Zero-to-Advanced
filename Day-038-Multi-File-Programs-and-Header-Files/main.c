/* Day 038 · Multi-File Programs and Header Files
 * Main program using a small math module
 */
// Compile: gcc main.c mathutils.c -o app -lm
// Run: ./app
#include <stdio.h>
#include "mathutils.h"

int main(void)
{
    printf("Module version: %s\n", MATHUTILS_VERSION);
    printf("factorial(10) = %llu\n", mu_factorial(10));
    printf("is_prime(97)  = %d\n", mu_is_prime(97));
    printf("gcd(84, 36)   = %d\n", mu_gcd(84, 36));
    printf("mean of 4 values = %.2f\n", mu_mean((double[]){2.5, 3.5, 4.0, 6.0}, 4));
    printf("functions called so far: %d\n", mu_calls);
    return 0;
}
