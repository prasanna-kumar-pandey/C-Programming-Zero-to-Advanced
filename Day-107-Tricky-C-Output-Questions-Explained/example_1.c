/* Day 107 · Tricky C Output Questions Explained
 * Fifteen classic output questions (predict, then run)
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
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
