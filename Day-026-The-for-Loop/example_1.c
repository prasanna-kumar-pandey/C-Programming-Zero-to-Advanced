/* Day 026 · The for Loop
 * Counting up, down and with steps
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

int main(void)
{
    for (int i = 1; i <= 10; i++)
        printf("%d ", i);
    printf("\n");

    for (int i = 10; i >= 1; i--)
        printf("%d ", i);
    printf("\n");

    for (int i = 0; i <= 50; i += 5)
        printf("%d ", i);
    printf("\n");

    for (int i = 1; i <= 1000; i *= 2)
        printf("%d ", i);
    printf("\n");
    return 0;
}
