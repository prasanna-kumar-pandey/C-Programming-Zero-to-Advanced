/* Day 021 · Decision Making: if and if-else
 * Pass or fail, even or odd
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
// Input: 57
#include <stdio.h>

int main(void)
{
    int marks;
    printf("Enter marks: ");
    scanf("%d", &marks);
    printf("\n");

    if (marks >= 40) {
        printf("Result: PASS\n");
    } else {
        printf("Result: FAIL\n");
    }

    if (marks % 2 == 0)
        printf("%d is even\n", marks);
    else
        printf("%d is odd\n", marks);

    if (marks == 100) {
        printf("Full marks, excellent!\n");
    }
    return 0;
}
