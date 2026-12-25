/* Day 037 · Recursion Problems: Tower of Hanoi, Ackermann and Backtracking
 * nCr, indirect recursion and Ackermann
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

long long nCr(int n, int r)
{
    if (r == 0 || r == n) return 1;
    return nCr(n - 1, r - 1) + nCr(n - 1, r);
}

int is_odd(int n);
int is_even(int n) { return n == 0 ? 1 : is_odd(n - 1); }   /* indirect recursion */
int is_odd(int n)  { return n == 0 ? 0 : is_even(n - 1); }

int ackermann(int m, int n)
{
    if (m == 0) return n + 1;
    if (n == 0) return ackermann(m - 1, 1);
    return ackermann(m - 1, ackermann(m, n - 1));
}

int main(void)
{
    printf("Row 6 of Pascal's triangle with nCr: ");
    for (int r = 0; r <= 6; r++)
        printf("%lld ", nCr(6, r));
    printf("\n7 is %s, 10 is %s\n", is_even(7) ? "even" : "odd", is_even(10) ? "even" : "odd");
    printf("ackermann(2, 3) = %d, ackermann(3, 3) = %d\n", ackermann(2, 3), ackermann(3, 3));
    return 0;
}
