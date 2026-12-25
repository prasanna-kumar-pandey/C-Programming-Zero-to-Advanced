# Day 030 · Number Programs: Prime, Armstrong, Perfect, Fibonacci, GCD and LCM

_Control Flow_

## Classic number problems (asked in every placement test)
| Problem | Idea |
|---------|------|
| **Prime** | no divisor from 2 to √n |
| **Armstrong** | sum of digits each raised to the number of digits equals the number (153, 370, 371, 407, 1634) |
| **Perfect** | sum of proper divisors equals the number (6, 28, 496, 8128) |
| **Strong** | sum of factorials of digits equals the number (145) |
| **Palindrome** | reverse equals the number |
| **Fibonacci** | each term = sum of the previous two |
| **GCD (HCF)** | Euclid: gcd(a, b) = gcd(b, a % b), stop when b = 0 |
| **LCM** | a × b / gcd(a, b) |
| **Prime factors** | divide by 2, 3, 5, … while divisible |
| **Decimal ↔ binary** | repeated division by 2 / multiply by powers of 2 |

## Efficiency matters
Checking divisors up to √n instead of n makes prime testing thousands of times faster for big numbers. Euclid's algorithm needs only a few steps even for huge numbers.

## Examples

### Example 1: Prime, perfect, Armstrong and strong numbers  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

int main(void)
{
    printf("Primes up to 50: ");
    for (int n = 2; n <= 50; n++) {
        int prime = 1;
        for (int d = 2; d * d <= n; d++)
            if (n % d == 0) { prime = 0; break; }
        if (prime) printf("%d ", n);
    }

    printf("\nPerfect numbers up to 10000: ");
    for (int n = 2; n <= 10000; n++) {
        int sum = 1;
        for (int d = 2; d * d <= n; d++)
            if (n % d == 0) {
                sum += d;
                if (d != n / d) sum += n / d;
            }
        if (sum == n) printf("%d ", n);
    }

    printf("\nArmstrong numbers up to 10000: ");
    for (int n = 1; n <= 10000; n++) {
        int digits = 0;
        for (int t = n; t > 0; t /= 10) digits++;
        int sum = 0;
        for (int t = n; t > 0; t /= 10) {
            int p = 1;
            for (int k = 0; k < digits; k++) p *= t % 10;
            sum += p;
        }
        if (sum == n) printf("%d ", n);
    }

    printf("\nStrong numbers up to 100000: ");
    int fact[10] = {1, 1, 2, 6, 24, 120, 720, 5040, 40320, 362880};
    for (int n = 1; n <= 100000; n++) {
        int sum = 0;
        for (int t = n; t > 0; t /= 10) sum += fact[t % 10];
        if (sum == n) printf("%d ", n);
    }
    printf("\n");
    return 0;
}
```

### Example 2: GCD, LCM, Fibonacci and prime factors  ([`example_2.c`](example_2.c))

```c
// Input: 84 120
#include <stdio.h>

int main(void)
{
    int a, b;
    printf("Two numbers: ");
    scanf("%d %d", &a, &b);

    int x = a, y = b;
    while (y != 0) {               /* Euclid's algorithm */
        int r = x % y;
        x = y;
        y = r;
    }
    printf("\nGCD(%d, %d) = %d\n", a, b, x);
    printf("LCM(%d, %d) = %d\n", a, b, a / x * b);

    printf("Fibonacci: ");
    long long f1 = 0, f2 = 1;
    for (int i = 0; i < 15; i++) {
        printf("%lld ", f1);
        long long next = f1 + f2;
        f1 = f2;
        f2 = next;
    }

    int n = a * b;
    printf("\nPrime factors of %d: ", n);
    for (int d = 2; d * d <= n; d++)
        while (n % d == 0) {
            printf("%d ", d);
            n /= d;
        }
    if (n > 1) printf("%d", n);
    printf("\n");
    return 0;
}
```

### Example 3: Number system conversions  ([`example_3.c`](example_3.c))

```c
// Input: 156
#include <stdio.h>

int main(void)
{
    int n;
    printf("Decimal number: ");
    scanf("%d", &n);

    /* decimal -> binary (collect remainders, print in reverse) */
    int bits[32], count = 0;
    for (int t = n; t > 0; t /= 2)
        bits[count++] = t % 2;
    printf("\nBinary : ");
    for (int i = count - 1; i >= 0; i--) printf("%d", bits[i]);

    printf("\nOctal  : %o\nHex    : %X\n", n, n);

    /* binary (written as decimal digits) -> decimal */
    long binary = 10011100;
    int value = 0, base = 1;
    for (long t = binary; t > 0; t /= 10) {
        value += (t % 10) * base;
        base *= 2;
    }
    printf("Binary %ld = decimal %d\n", binary, value);
    return 0;
}
```

## Practice

1. Print all twin primes below 200 (pairs like 11, 13).
2. Check whether a number is a "neon number" (sum of digits of its square equals the number, e.g. 9).
3. Find the GCD of three numbers.
4. Print the Fibonacci numbers below 1,000,000 and count how many of them are even.
5. Convert a binary string like "101101" read with scanf("%s") to decimal.

---

[⬅ Day 029](../Day-029-Pattern-Programs/README.md) · [🏠 Home](../README.md) · [Day 031 ➡](../Day-031-Practice-Day-Menu-Driven-Programs-and-Games-with-Loops/README.md)
