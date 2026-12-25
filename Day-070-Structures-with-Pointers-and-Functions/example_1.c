/* Day 070 · Structures with Pointers and Functions
 * The arrow operator and functions taking struct pointers
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

struct Account {
    long number;
    char holder[30];
    double balance;
};

void deposit(struct Account *a, double amount)
{
    a->balance += amount;                /* changes the caller's struct */
}

int withdraw(struct Account *a, double amount)
{
    if (amount > a->balance) return 0;
    a->balance -= amount;
    return 1;
}

void print_account(const struct Account *a)   /* read-only, no copy */
{
    printf("A/c %ld  %-12s  Rs %.2f\n", a->number, a->holder, a->balance);
}

int main(void)
{
    struct Account acc = {1234567890L, "Meenakshi", 5000};
    struct Account *p = &acc;

    deposit(p, 2500);
    print_account(p);
    if (!withdraw(&acc, 10000)) printf("Withdrawal of 10000 refused\n");
    withdraw(&acc, 1200);
    print_account(&acc);
    printf("(*p).balance = %.2f, p->balance = %.2f\n", (*p).balance, p->balance);
    return 0;
}
