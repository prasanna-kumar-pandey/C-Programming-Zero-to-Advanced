# Day 107 · Tricky C Output Questions Explained

_Interview Preparation_

## How to approach output questions
1. Check **types**: integer division, char arithmetic, signed/unsigned.
2. Check **precedence** and **associativity**.
3. Watch for **side effects**: `++`, `--`, assignments inside conditions.
4. Remember **sizeof** is computed at compile time and doesn't evaluate its operand.
5. Know what is **undefined/unspecified** (then the honest answer is "undefined").
6. `printf` returns the number of characters printed; `scanf` returns the number of items read.

The program below runs a set of classic questions and prints the answers. Try to predict each line before running it!

## Examples

### Example 1: Fifteen classic output questions (predict, then run)  ([`example_1.c`](example_1.c))

```c
// Note: clang warns about some of these on purpose (they are tricks that real code should avoid).
#include <stdio.h>
#include <string.h>

int f(void) { static int n = 0; return ++n; }

int main(void)
{
    /* Q1: integer division and modulus */
    printf("Q1:  %d %d %d\n", 7 / 2, -7 / 2, -7 % 2);                  /* 3 -3 -1 */

    /* Q2: char arithmetic */
    char c = 'A' + 2;
    printf("Q2:  %c %d\n", c, c);                                       /* C 67 */

    /* Q3: printf returns the number of characters printed */
    int n = printf("hello\n");
    printf("Q3:  %d\n", n);                                             /* 6 */

    /* Q4: sizeof does not evaluate its operand */
    int x = 5;
    size_t s = sizeof(x++);
    printf("Q4:  %zu %d\n", s, x);                                      /* 4 5 */

    /* Q5: pre and post increment */
    int a = 5, b = a++ + 2, d = ++a * 2;
    printf("Q5:  %d %d %d\n", a, b, d);                                 /* 7 7 14 */

    /* Q6: assignment inside if */
    int y = 0;
    if ((y = 3)) printf("Q6:  inside, y = %d\n", y);                   /* inside, y = 3 */

    /* Q7: comma operator: evaluates left to right, the value is the last one */
    int t, z = (t = 1, t + 2);
    printf("Q7:  %d\n", z);                                             /* 3 */

    /* Q8: string length vs size */
    char str[] = "C\0lang";
    printf("Q8:  %zu %zu\n", strlen(str), sizeof str);                  /* 1 7 */

    /* Q9: static variable keeps its value */
    f(); f();
    printf("Q9:  %d\n", f());                                           /* 3 */

    /* Q10: unsigned comparison */
    unsigned int u = 1;
    int neg = -1;
    printf("Q10: %s\n", (unsigned)neg > u ? "-1 > 1 as unsigned" : "-1 < 1");   /* -1 > 1 as unsigned */

    /* Q11: switch fall-through */
    printf("Q11:");
    switch (2) {
    case 1: printf(" one");      /* fall through */
    case 2: printf(" two");      /* fall through */
    case 3: printf(" three"); break;
    default: printf(" other");
    }
    printf("\n");                                                       /* two three */

    /* Q12: pointer arithmetic */
    int arr[] = {10, 20, 30, 40};
    int *p = arr;
    printf("Q12: %d %d %d\n", *(p + 2), *p + 2, p[3]);                  /* 30 12 40 */

    /* Q13: octal literal */
    printf("Q13: %d\n", 010 + 1);                                       /* 9 */

    /* Q14: logical vs bitwise */
    printf("Q14: %d %d %d %d\n", 6 & 3, 6 && 3, 6 | 3, 6 || 3);         /* 2 1 7 1 */

    /* Q15: ternary right associativity */
    int m = 5;
    printf("Q15: %s\n", m > 10 ? "big" : m > 3 ? "medium" : "small");   /* medium */
    return 0;
}
```

### Example 2: More questions: loops, pointers and strings  ([`example_2.c`](example_2.c))

```c
// Note: clang warns about "WORLD" + 3 on purpose (it looks like string appending, but it is pointer arithmetic).
#include <stdio.h>

int main(void)
{
    /* Q16: semicolon after for */
    int i;
    for (i = 0; i < 3; i++);
    printf("Q16: %d\n", i);                                   /* 3 (empty loop body) */

    /* Q17: loop with a char counter */
    int count = 0;
    for (unsigned char ch = 250; ch != 4; ch++) count++;
    printf("Q17: %d\n", count);                               /* 10 (wraps 255 -> 0) */

    /* Q18: array name vs &array */
    int a[5];
    printf("Q18: %td %td\n", (a + 1) - a, (char *)(&a + 1) - (char *)a);   /* 1 20 */

    /* Q19: string literal indexing */
    printf("Q19: %c %c\n", "HELLO"[1], *("WORLD" + 3));       /* E L */

    /* Q20: nested printf */
    printf("Q20: %d\n", printf("ab"));                        /* abQ20: 2  (the inner printf runs first) */

    /* Q21: shadowing in a block */
    int v = 1;
    { int v = 2; v++; (void)v; }
    printf("Q21: %d\n", v);                                   /* 1 */

    /* Q22: while with post-decrement */
    int k = 3;
    while (k--) printf("Q22: k=%d\n", k);                     /* 2, 1, 0 */
    printf("Q22: after the loop k = %d\n", k);                /* -1 */

    /* Q23: float precision */
    float fl = 0.1f;
    printf("Q23: %s\n", fl == 0.1 ? "equal" : "not equal");   /* not equal: 0.1f is a float, 0.1 a double */

    /* Q24: character constants are ints in C */
    printf("Q24: %zu %zu\n", sizeof('A'), sizeof(char));      /* 4 1 */
    return 0;
}
```

## Practice

1. Predict: `int x = 10; printf("%d %d", x << 1, x >> 1);`
2. Predict: `char s[10] = "abc"; printf("%zu %zu", sizeof s, strlen(s));`
3. Predict: `int a[] = {1, 2, 3}; int *p = a + 1; printf("%d", p[-1]);`
4. Which of these are undefined: `i = i++;`, `a[i] = i;`, `printf("%d %d", i++, i);`, `x = y = 0;`?

---

[⬅ Day 106](../Day-106-Graphs-Representation-BFS-DFS-and-Shortest-Paths/README.md) · [🏠 Home](../README.md) · [Day 108 ➡](../Day-108-C-Theory-Questions-for-Interviews-and-Exams/README.md)
