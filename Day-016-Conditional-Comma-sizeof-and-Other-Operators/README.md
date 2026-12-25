# Day 016 · Conditional, Comma, sizeof and Other Operators

_Basics_

## Conditional (ternary) operator `?:`
`condition ? value_if_true : value_if_false` — the only operator with three operands. It is an **expression**, so it can be used inside printf or an assignment:
```c
int max = (a > b) ? a : b;
printf("%s\n", n % 2 == 0 ? "even" : "odd");
```
Can be nested (`a > b ? (a > c ? a : c) : (b > c ? b : c)`), but don't overdo it.

## Comma operator
`a, b` evaluates `a`, then `b`, and the result is `b`. Mostly used in `for` loops: `for (i = 0, j = n - 1; i < j; i++, j--)`.
(The commas in a function call or a declaration are separators, not the comma operator.)

## sizeof
Gives the size in bytes (type `size_t`, print with `%zu`). It is evaluated at **compile time** (except for variable-length arrays); `sizeof(x++)` does **not** increment x. Number of elements of an array: `sizeof arr / sizeof arr[0]`.

## Other operators (covered in later phases)
| Operator | Meaning |
|----------|---------|
| `&x` | address of x |
| `*p` | value at address p |
| `a[i]` | array element |
| `f(x)` | function call |
| `s.member`, `p->member` | structure member |
| `(type)x` | cast |

## Examples

### Example 1: The ternary operator  ([`example_1.c`](example_1.c))

```c
// Input: 14 27 9
#include <stdio.h>

int main(void)
{
    int a, b, c;
    printf("Enter three numbers: ");
    scanf("%d %d %d", &a, &b, &c);

    int max2 = (a > b) ? a : b;
    int max3 = (a > b) ? (a > c ? a : c) : (b > c ? b : c);
    printf("\nLarger of first two: %d\n", max2);
    printf("Largest of three   : %d\n", max3);
    printf("%d is %s\n", a, a % 2 == 0 ? "even" : "odd");

    int units = 250;
    double rate = units <= 100 ? 3.5 : units <= 200 ? 4.5 : 6.0;
    printf("Rate for %d units: Rs %.2f/unit\n", units, rate);
    return 0;
}
```

### Example 2: The comma operator and sizeof  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int main(void)
{
    int x = (printf("first "), printf("second "), 42);   /* value of the last expression */
    printf("\nx = %d\n", x);

    for (int i = 0, j = 10; i < j; i += 3, j -= 3)
        printf("i = %d, j = %d\n", i, j);

    int n = 5;
    size_t s = sizeof(n++);              /* not evaluated: n stays 5 (clang even warns about it) */
    printf("sizeof(n++) = %zu, n = %d\n", s, n);

    double readings[24];
    printf("Array of %zu bytes holds %zu doubles\n", sizeof readings, sizeof readings / sizeof readings[0]);
    return 0;
}
```

### Example 3: Address-of and indirection: a first look at pointers  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

int main(void)
{
    int marks = 91;
    int *p = &marks;          /* p holds the address of marks */

    printf("Value of marks      : %d\n", marks);
    printf("Address of marks    : %p\n", (void *)&marks);
    printf("Value stored in p   : %p\n", (void *)p);
    printf("Value at address p  : %d\n", *p);

    *p = 95;                  /* change marks through the pointer */
    printf("marks after *p = 95 : %d\n", marks);
    return 0;
}
```

## Practice

1. Use the ternary operator to print "Pass" or "Fail" (pass marks 40).
2. Find the absolute value of a number with `?:`.
3. Print the number of elements of an array of 50 floats using sizeof.
4. What is the value of `y` after `int y = (3, 4, 5);`?

---

[⬅ Day 015](../Day-015-Bitwise-Operators/README.md) · [🏠 Home](../README.md) · [Day 017 ➡](../Day-017-Operator-Precedence-and-Associativity/README.md)
