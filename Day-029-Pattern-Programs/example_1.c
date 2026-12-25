/* Day 029 · Pattern Programs
 * Star patterns: pyramid, inverted pyramid and diamond
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

int main(void)
{
    int n = 5;

    printf("Pyramid:\n");
    for (int i = 1; i <= n; i++) {
        for (int s = 1; s <= n - i; s++) putchar(' ');
        for (int k = 1; k <= 2 * i - 1; k++) putchar('*');
        putchar('\n');
    }

    printf("\nInverted right triangle:\n");
    for (int i = n; i >= 1; i--) {
        for (int k = 1; k <= i; k++) printf("* ");
        putchar('\n');
    }

    printf("\nDiamond:\n");
    for (int i = 1; i <= n; i++) {
        for (int s = 1; s <= n - i; s++) putchar(' ');
        for (int k = 1; k <= 2 * i - 1; k++) putchar('*');
        putchar('\n');
    }
    for (int i = n - 1; i >= 1; i--) {
        for (int s = 1; s <= n - i; s++) putchar(' ');
        for (int k = 1; k <= 2 * i - 1; k++) putchar('*');
        putchar('\n');
    }

    printf("\nHollow square:\n");
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++)
            printf("%c ", (i == 1 || i == n || j == 1 || j == n) ? '*' : ' ');
        putchar('\n');
    }
    return 0;
}
