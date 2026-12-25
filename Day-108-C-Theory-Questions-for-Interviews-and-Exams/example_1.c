/* Day 108 · C Theory Questions for Interviews and Exams
 * Demonstrating malloc vs calloc, sizeof vs strlen, and endianness
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    int *c = calloc(4, sizeof *c);
    if (!c) return 1;
    printf("calloc gives zeros: %d %d %d %d\n", c[0], c[1], c[2], c[3]);
    free(c);

    char name[20] = "Kurukshetra";
    printf("sizeof name = %zu, strlen(name) = %zu\n", sizeof name, strlen(name));

    unsigned int x = 1;
    printf("this machine is %s-endian\n", *(unsigned char *)&x == 1 ? "little" : "big");

    struct S { char a; int b; };
    union U { char a; int b; };
    printf("struct size %zu, union size %zu\n", sizeof(struct S), sizeof(union U));
    return 0;
}
