/* Day 087 · Date and Time: time.h
 * Timing code with clock()
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <time.h>

long long fib_slow(int n) { return n < 2 ? n : fib_slow(n - 1) + fib_slow(n - 2); }

int main(void)
{
    clock_t t0 = clock();
    long long r = fib_slow(30);
    clock_t t1 = clock();
    printf("fib_slow(30) = %lld took %.3f s of CPU time\n", r, (double)(t1 - t0) / CLOCKS_PER_SEC);

    t0 = clock();
    volatile double x = 0;
    for (long i = 0; i < 20000000; i++) x += i * 0.5;
    t1 = clock();
    printf("20 million multiply-adds took %.3f s\n", (double)(t1 - t0) / CLOCKS_PER_SEC);

    struct timespec a, b;                       /* C11 wall-clock timer */
    timespec_get(&a, TIME_UTC);
    for (volatile int i = 0; i < 1000000; i++) { }
    timespec_get(&b, TIME_UTC);
    printf("empty loop of 1 million: %.3f ms\n", (b.tv_sec - a.tv_sec) * 1e3 + (b.tv_nsec - a.tv_nsec) / 1e6);
    return 0;
}
