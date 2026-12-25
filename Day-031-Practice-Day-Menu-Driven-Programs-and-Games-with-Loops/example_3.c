/* Day 031 · Practice Day: Menu-Driven Programs and Games with Loops
 * Rock, paper, scissors against the computer
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
// Input: r
// Input: p
// Input: s
// Input: q
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    srand(3);
    const char *names[] = {"rock", "paper", "scissors"};
    int you_win = 0, cpu_win = 0;
    char c;

    printf("r = rock, p = paper, s = scissors, q = quit\n");
    while (printf("Your move: "), scanf(" %c", &c) == 1 && c != 'q') {
        int me = c == 'r' ? 0 : c == 'p' ? 1 : c == 's' ? 2 : -1;
        if (me < 0) { printf("Invalid move\n"); continue; }
        int cpu = rand() % 3;
        printf("%s vs %s: ", names[me], names[cpu]);
        if (me == cpu)                  printf("draw\n");
        else if ((me - cpu + 3) % 3 == 1) { printf("you win\n"); you_win++; }
        else                            { printf("computer wins\n"); cpu_win++; }
    }
    printf("\nFinal score: you %d, computer %d\n", you_win, cpu_win);
    return 0;
}
