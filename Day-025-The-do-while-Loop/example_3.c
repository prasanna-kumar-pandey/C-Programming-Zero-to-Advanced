/* Day 025 · The do-while Loop
 * do-while runs at least once; while may not run at all
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

int main(void)
{
    int i = 10;

    printf("while: ");
    while (i < 5) {
        printf("%d ", i);
        i++;
    }
    printf("(nothing printed)\n");

    i = 10;
    printf("do-while: ");
    do {
        printf("%d ", i);
        i++;
    } while (i < 5);
    printf("(printed once)\n");

    /* Reversing a number works with do-while even for 0 */
    int n = 0, rev = 0;
    do {
        rev = rev * 10 + n % 10;
        n /= 10;
    } while (n > 0);
    printf("Reverse of 0 = %d\n", rev);
    return 0;
}
