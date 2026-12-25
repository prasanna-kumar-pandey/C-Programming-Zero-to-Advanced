/* Day 025 · The do-while Loop
 * Menu-driven program with do-while
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
// Input: 1 1000
// Input: 2 300
// Input: 3
// Input: 4
#include <stdio.h>

int main(void)
{
    int choice;
    double balance = 0, amount;

    do {
        printf("\n--- Wallet ---\n1. Add money\n2. Spend\n3. Balance\n4. Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) break;
        switch (choice) {
        case 1:
            scanf("%lf", &amount);
            balance += amount;
            printf("Added %.2f\n", amount);
            break;
        case 2:
            scanf("%lf", &amount);
            if (amount > balance) printf("Not enough balance!\n");
            else { balance -= amount; printf("Spent %.2f\n", amount); }
            break;
        case 3:
            printf("Balance: %.2f\n", balance);
            break;
        case 4:
            printf("Goodbye!\n");
            break;
        default:
            printf("Invalid choice\n");
        }
    } while (choice != 4);
    return 0;
}
