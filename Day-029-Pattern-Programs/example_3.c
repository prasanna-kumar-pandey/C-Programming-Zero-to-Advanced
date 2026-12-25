/* Day 029 · Pattern Programs
 * Letter patterns and a butterfly
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

int main(void)
{
    int n = 5;

    printf("Letters:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j <= i; j++) printf("%c ", 'A' + j);
        putchar('\n');
    }

    printf("\nLetter pyramid:\n");
    for (int i = 0; i < n; i++) {
        for (int s = 0; s < n - i - 1; s++) putchar(' ');
        for (int j = 0; j <= i; j++) putchar('A' + j);
        for (int j = i - 1; j >= 0; j--) putchar('A' + j);
        putchar('\n');
    }

    printf("\nButterfly:\n");
    for (int i = 1; i <= 2 * n - 1; i++) {
        int k = i <= n ? i : 2 * n - i;        /* stars on each side */
        for (int j = 1; j <= k; j++) putchar('*');
        for (int j = 1; j <= 2 * (n - k); j++) putchar(' ');
        for (int j = 1; j <= k; j++) putchar('*');
        putchar('\n');
    }
    return 0;
}
