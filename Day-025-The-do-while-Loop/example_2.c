/* Day 025 · The do-while Loop
 * Ask until the input is valid
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
// Input: 15
// Input: -3
// Input: 9
#include <stdio.h>

int main(void)
{
    int rating;
    do {
        printf("Rate the course (1-10): ");
        scanf("%d", &rating);
        printf("\n");
        if (rating < 1 || rating > 10)
            printf("Please enter a number between 1 and 10.\n");
    } while (rating < 1 || rating > 10);

    printf("Thanks! You rated %d/10.\n", rating);
    return 0;
}
