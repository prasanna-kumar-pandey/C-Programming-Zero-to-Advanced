/* Day 037 · Recursion Problems: Tower of Hanoi, Ackermann and Backtracking
 * Tower of Hanoi
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

int moves = 0;

void hanoi(int n, char from, char to, char spare)
{
    if (n == 0)
        return;
    hanoi(n - 1, from, spare, to);           /* move n-1 disks out of the way */
    printf("Move disk %d from %c to %c\n", n, from, to);
    moves++;
    hanoi(n - 1, spare, to, from);           /* put them back on top */
}

int main(void)
{
    int disks = 3;
    hanoi(disks, 'A', 'C', 'B');
    printf("Total moves: %d (2^%d - 1 = %d)\n", moves, disks, (1 << disks) - 1);
    return 0;
}
