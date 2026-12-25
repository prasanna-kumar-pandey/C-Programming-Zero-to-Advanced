/* Day 039 · Arrays: Declaration, Initialization and Indexing
 * Declare, fill, read and print an array
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
// Input: 78 92 65 88 71
#include <stdio.h>

#define N 5

int main(void)
{
    int marks[N];
    printf("Enter %d marks: ", N);
    for (int i = 0; i < N; i++)
        scanf("%d", &marks[i]);

    printf("\nIndex  Marks  Address\n");
    for (int i = 0; i < N; i++)
        printf("%5d  %5d  %p\n", i, marks[i], (void *)&marks[i]);

    marks[2] = 70;                      /* change one element */
    printf("After re-evaluation marks[2] = %d\n", marks[2]);
    printf("The array uses %zu bytes for %zu elements\n", sizeof marks, sizeof marks / sizeof marks[0]);
    return 0;
}
