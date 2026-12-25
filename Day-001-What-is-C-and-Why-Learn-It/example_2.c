/* Day 001 · What is C and Why Learn It
 * C is fast: adding numbers from 1 to 100 million
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>
#include <time.h>

int main(void)
{
    clock_t start = clock();

    long long sum = 0;
    for (long long i = 1; i <= 100000000LL; i++)
        sum += i;

    double seconds = (double)(clock() - start) / CLOCKS_PER_SEC;
    printf("Sum = %lld\n", sum);
    printf("Time taken: %.3f seconds\n", seconds);
    return 0;
}
