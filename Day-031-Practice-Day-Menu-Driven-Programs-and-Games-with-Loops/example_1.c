/* Day 031 · Practice Day: Menu-Driven Programs and Games with Loops
 * Number guessing game
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
// Input: 50
// Input: 75
// Input: 88
// Input: 81
// Input: 78
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    srand(7);       /* fixed seed: same number every run (it may differ on another OS).
                       Use srand(time(NULL)) with <time.h> for a new number each run. */
    int secret = rand() % 100 + 1;
    int guess, tries = 0;

    printf("I am thinking of a number from 1 to 100.\n");
    do {
        printf("Your guess: ");
        if (scanf("%d", &guess) != 1) {
            printf("\nNo more input. The number was %d.\n", secret);
            return 0;
        }
        tries++;
        if (guess < secret)      printf("%d -> Higher!\n", guess);
        else if (guess > secret) printf("%d -> Lower!\n", guess);
    } while (guess != secret);

    printf("%d -> Correct! You needed %d tries.\n", guess, tries);
    return 0;
}
