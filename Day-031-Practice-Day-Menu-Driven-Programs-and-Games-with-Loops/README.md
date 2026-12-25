# Day 031 · Practice Day: Menu-Driven Programs and Games with Loops

_Control Flow_

## Combining everything so far
A typical complete beginner program:
1. shows a **menu** in a `do-while` loop,
2. reads the choice with **scanf** and checks it,
3. uses **switch** to perform the action,
4. uses **loops** and **if** inside each action,
5. repeats until the user chooses Exit.

## Random numbers (preview of stdlib.h)
`rand()` returns a pseudo-random number from 0 to `RAND_MAX`. `rand() % 100 + 1` gives 1…100. Call `srand(time(NULL))` **once** at the start so you get different numbers on every run. (For testing we use a fixed seed, `srand(7)`, so the output is repeatable.)

## Examples

### Example 1: Number guessing game  ([`example_1.c`](example_1.c))

```c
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
```

### Example 2: Number toolkit menu  ([`example_2.c`](example_2.c))

```c
// Input: 1 29
// Input: 2 5
// Input: 3 1234
// Input: 0
#include <stdio.h>

int main(void)
{
    int choice, n;
    do {
        printf("\n1. Prime check  2. Factorial  3. Sum of digits  0. Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) break;
        if (choice == 0) break;
        printf("Number: ");
        if (scanf("%d", &n) != 1) break;
        printf("\n");

        switch (choice) {
        case 1: {
            int prime = n > 1;
            for (int d = 2; d * d <= n; d++)
                if (n % d == 0) { prime = 0; break; }
            printf("%d is %s\n", n, prime ? "prime" : "not prime");
            break;
        }
        case 2: {
            unsigned long long f = 1;
            for (int i = 2; i <= n; i++) f *= i;
            printf("%d! = %llu\n", n, f);
            break;
        }
        case 3: {
            int s = 0;
            for (int t = n; t > 0; t /= 10) s += t % 10;
            printf("Sum of digits of %d = %d\n", n, s);
            break;
        }
        default:
            printf("Invalid choice\n");
        }
    } while (1);
    printf("\nBye!\n");
    return 0;
}
```

### Example 3: Rock, paper, scissors against the computer  ([`example_3.c`](example_3.c))

```c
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
```

## Practice

1. Add a "play again?" question to the guessing game and keep the best score.
2. Make a unit-converter menu (km↔miles, kg↔pounds, °C↔°F).
3. Write a simple ATM menu with a PIN check, balance enquiry, deposit and withdrawal.
4. Print a calendar of a month given the number of days and the starting weekday.

---

[⬅ Day 030](../Day-030-Number-Programs-Prime-Armstrong-Perfect-Fibonacci-GCD-and-LCM/README.md) · [🏠 Home](../README.md) · [Day 032 ➡](../Day-032-Functions-Definition-Declaration-and-Calling/README.md)
