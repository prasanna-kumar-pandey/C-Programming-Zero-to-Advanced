/* Day 061 · Pointers to Pointers, Arrays of Pointers and Pointers to Arrays
 * Array of pointers: a jagged table
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

int main(void)
{
    int week1[] = {3, 5, 2};
    int week2[] = {7, 1, 4, 6, 2};
    int week3[] = {8};
    int *weeks[3] = {week1, week2, week3};       /* array of pointers */
    int sizes[3] = {3, 5, 1};

    for (int w = 0; w < 3; w++) {
        printf("week %d:", w + 1);
        for (int d = 0; d < sizes[w]; d++)
            printf(" %d", weeks[w][d]);          /* weeks[w] is an int*, so [d] works */
        printf("\n");
    }

    int a = 1, b = 2, c = 3;
    int *ptrs[] = {&a, &b, &c};
    for (int i = 0; i < 3; i++) *ptrs[i] *= 10;
    printf("a = %d, b = %d, c = %d\n", a, b, c);
    return 0;
}
