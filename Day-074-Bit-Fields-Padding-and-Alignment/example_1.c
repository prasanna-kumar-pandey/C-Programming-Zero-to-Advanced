/* Day 074 · Bit Fields, Padding and Alignment
 * Padding: same members, different order, different size
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>
#include <stddef.h>

struct Bad  { char c;  double d; char e; int i; };
struct Good { double d; int i; char c; char e; };

int main(void)
{
    printf("struct Bad : size %zu\n", sizeof(struct Bad));
    printf("   c at %zu, d at %zu, e at %zu, i at %zu\n",
           offsetof(struct Bad, c), offsetof(struct Bad, d), offsetof(struct Bad, e), offsetof(struct Bad, i));
    printf("struct Good: size %zu\n", sizeof(struct Good));
    printf("   d at %zu, i at %zu, c at %zu, e at %zu\n",
           offsetof(struct Good, d), offsetof(struct Good, i), offsetof(struct Good, c), offsetof(struct Good, e));
    printf("alignment: char %zu, int %zu, double %zu\n", _Alignof(char), _Alignof(int), _Alignof(double));
    printf("An array of 1000 Bad structs wastes %zu bytes compared to Good\n",
           1000 * (sizeof(struct Bad) - sizeof(struct Good)));
    return 0;
}
