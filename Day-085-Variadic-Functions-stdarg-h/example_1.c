/* Day 085 · Variadic Functions: stdarg.h
 * Sum and average with a count, max with a sentinel
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>
#include <stdarg.h>

double average(int count, ...)
{
    va_list ap;
    va_start(ap, count);
    double sum = 0;
    for (int i = 0; i < count; i++)
        sum += va_arg(ap, double);
    va_end(ap);
    return count ? sum / count : 0;
}

int max_of(int first, ...)               /* list ends with -1 */
{
    va_list ap;
    va_start(ap, first);
    int best = first;
    for (int x = va_arg(ap, int); x != -1; x = va_arg(ap, int))
        if (x > best) best = x;
    va_end(ap);
    return best;
}

int main(void)
{
    printf("average(3, ...) = %.2f\n", average(3, 10.0, 20.0, 45.0));
    printf("average(5, ...) = %.2f\n", average(5, 229.5, 230.1, 231.0, 228.8, 230.6));
    printf("max_of(...) = %d\n", max_of(12, 45, 7, 88, 23, -1));
    return 0;
}
