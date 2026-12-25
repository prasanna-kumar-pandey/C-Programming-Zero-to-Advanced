# Day 036 · Recursion: Functions that Call Themselves

_Functions_

## What is recursion?
A **recursive function** calls itself to solve a **smaller version** of the same problem.

Every recursive function needs:
1. a **base case** that stops the recursion (answer known directly),
2. a **recursive case** that moves towards the base case.

```c
int factorial(int n) {
    if (n <= 1) return 1;            // base case
    return n * factorial(n - 1);     // recursive case: smaller problem
}
```

## How it works: the call stack
Each call gets its own **stack frame** (its own copy of parameters and locals). `factorial(4)` waits for `factorial(3)`, which waits for `factorial(2)`, … then the results return in reverse order:
```
factorial(4) = 4 * factorial(3)
                   = 3 * factorial(2)
                         = 2 * factorial(1) = 2 * 1
               → 4 * 3 * 2 * 1 = 24
```
Without a base case (or with a very deep recursion) the stack runs out: **stack overflow** (crash).

## Recursion vs. iteration
| | Recursion | Iteration (loops) |
|---|---|---|
| Code | short, close to the math definition | sometimes longer |
| Memory | one stack frame per call | constant |
| Speed | function-call overhead | faster |
| Best for | trees, divide and conquer (merge sort, quick sort), backtracking, Tower of Hanoi | simple counting, sums |

**Tail recursion**: the recursive call is the last action. Compilers can turn it into a loop with optimisation (`-O2`).

## Types
Direct (calls itself), indirect (A calls B, B calls A), tail, non-tail, tree recursion (several calls, like Fibonacci).

## Examples

### Example 1: Factorial and the call stack, traced  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

unsigned long long factorial(int n, int depth)
{
    for (int i = 0; i < depth; i++) printf("  ");
    printf("factorial(%d) called\n", n);
    if (n <= 1)
        return 1;                                   /* base case */
    unsigned long long result = n * factorial(n - 1, depth + 1);
    for (int i = 0; i < depth; i++) printf("  ");
    printf("factorial(%d) returns %llu\n", n, result);
    return result;
}

int main(void)
{
    printf("Result: %llu\n", factorial(5, 0));
    return 0;
}
```

### Example 2: Sum of digits, power, GCD and reverse printing  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int sum_digits(int n)          { return n == 0 ? 0 : n % 10 + sum_digits(n / 10); }
int gcd(int a, int b)          { return b == 0 ? a : gcd(b, a % b); }       /* tail recursive */

double power(double x, int n)  /* fast power: x^n = (x^(n/2))^2 */
{
    if (n == 0) return 1;
    if (n < 0)  return 1 / power(x, -n);
    double half = power(x, n / 2);
    return n % 2 == 0 ? half * half : half * half * x;
}

void print_binary(int n)
{
    if (n > 1)
        print_binary(n / 2);   /* print the higher bits first */
    printf("%d", n % 2);
}

void count_down(int n)
{
    if (n == 0) { printf("Lift off!\n"); return; }
    printf("%d ", n);
    count_down(n - 1);
}

int main(void)
{
    printf("sum_digits(98765) = %d\n", sum_digits(98765));
    printf("gcd(1071, 462)    = %d\n", gcd(1071, 462));
    printf("power(2, 30)      = %.0f\n", power(2, 30));
    printf("power(2, -3)      = %f\n", power(2, -3));
    printf("binary of 37      = ");
    print_binary(37);
    printf("\n");
    count_down(5);
    return 0;
}
```

### Example 3: Fibonacci: slow tree recursion vs. a fast loop  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

long long calls = 0;

long long fib_recursive(int n)
{
    calls++;
    if (n < 2) return n;
    return fib_recursive(n - 1) + fib_recursive(n - 2);   /* two calls: work explodes */
}

long long fib_loop(int n)
{
    long long a = 0, b = 1;
    for (int i = 0; i < n; i++) {
        long long t = a + b;
        a = b;
        b = t;
    }
    return a;
}

int main(void)
{
    for (int n = 10; n <= 30; n += 10) {
        calls = 0;
        long long r = fib_recursive(n);
        printf("fib(%d) = %lld: recursive version made %lld calls, loop made %d steps\n",
               n, r, calls, n);
    }
    printf("fib(90) with the loop = %lld\n", fib_loop(90));
    return 0;
}
```

## Practice

1. Write a recursive function for the sum 1 + 2 + … + n.
2. Write a recursive function that counts the digits of a number.
3. Write a recursive function that checks whether a number is a palindrome (hint: pass the reversed-so-far value).
4. Trace `gcd(48, 18)` on paper showing every call.
5. Why does `fib_recursive(50)` take so long? How many calls would it make (roughly)?

---

[⬅ Day 035](../Day-035-Storage-Classes-auto-register-static-and-extern/README.md) · [🏠 Home](../README.md) · [Day 037 ➡](../Day-037-Recursion-Problems-Tower-of-Hanoi-Ackermann-and-Backtracking/README.md)
