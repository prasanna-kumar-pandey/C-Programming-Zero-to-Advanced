/* Day 072 · Unions
 * Size of a union and shared memory
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

union Data {
    int i;
    double d;
    char s[12];
};

struct DataStruct {
    int i;
    double d;
    char s[12];
};

int main(void)
{
    union Data u;
    printf("sizeof union = %zu, sizeof struct = %zu\n", sizeof(union Data), sizeof(struct DataStruct));
    printf("addresses: &u.i = %p, &u.d = %p, &u.s = %p (all the same)\n",
           (void *)&u.i, (void *)&u.d, (void *)&u.s);

    u.i = 65;
    printf("after u.i = 65: u.i = %d\n", u.i);
    u.d = 2.5;                       /* overwrites the bytes of i */
    printf("after u.d = 2.5: u.d = %.1f (u.i is no longer meaningful)\n", u.d);
    return 0;
}
