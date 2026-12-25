/* Day 036 · Recursion: Functions that Call Themselves
 * Fibonacci: slow tree recursion vs. a fast loop
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

long long calls = 0;

long long fib_recursive(int n)
{
    calls++;
    if (n < 2) return n;
    return fib_recursive(n - 1) + fib_recursive(n - 2);   /* two calls: work explodes */
}

long long fib_loop(int n)
{
    long long a = 0, b = 1;
    for (int i = 0; i < n; i++) {
        long long t = a + b;
        a = b;
        b = t;
    }
    return a;
}

int main(void)
{
    for (int n = 10; n <= 30; n += 10) {
        calls = 0;
        long long r = fib_recursive(n);
        printf("fib(%d) = %lld: recursive version made %lld calls, loop made %d steps\n",
               n, r, calls, n);
    }
    printf("fib(90) with the loop = %lld\n", fib_loop(90));
    return 0;
}
