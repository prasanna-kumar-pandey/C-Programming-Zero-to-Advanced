/* Day 070 · Structures with Pointers and Functions
 * By value vs. by pointer: copies and speed
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

struct Big {
    double samples[1000];        /* 8000 bytes */
    int count;
};

void reset_by_value(struct Big b)                     /* changes a copy */
{
    b.count = 0;
    printf("  inside reset_by_value the copy has count = %d\n", b.count);
}
void reset_by_pointer(struct Big *b)    { b->count = 0; }

double average(const struct Big *b)     /* const pointer: no copy, no changes */
{
    double s = 0;
    for (int i = 0; i < b->count; i++) s += b->samples[i];
    return b->count ? s / b->count : 0;
}

int main(void)
{
    static struct Big data;             /* static: too big for comfort on the stack */
    for (int i = 0; i < 10; i++) data.samples[i] = i * 1.5;
    data.count = 10;

    printf("sizeof(struct Big) = %zu bytes (copied on every by-value call)\n", sizeof data);
    printf("average = %.2f\n", average(&data));
    reset_by_value(data);
    printf("after reset_by_value: count = %d\n", data.count);
    reset_by_pointer(&data);
    printf("after reset_by_pointer: count = %d\n", data.count);
    return 0;
}
