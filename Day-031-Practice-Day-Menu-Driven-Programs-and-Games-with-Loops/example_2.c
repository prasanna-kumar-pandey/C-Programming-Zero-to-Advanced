/* Day 031 · Practice Day: Menu-Driven Programs and Games with Loops
 * Number toolkit menu
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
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
