/* Day 101 · Stacks: Array and Linked Implementations and Applications
 * A linked stack and evaluating postfix expressions
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct SNode { double value; struct SNode *next; } SNode;

void push(SNode **top, double v)
{
    SNode *n = malloc(sizeof *n);
    if (!n) exit(1);
    n->value = v;
    n->next = *top;
    *top = n;
}

int pop(SNode **top, double *out)
{
    if (!*top) return 0;                 /* underflow */
    SNode *n = *top;
    *out = n->value;
    *top = n->next;
    free(n);
    return 1;
}

int eval_postfix(const char *expr, double *result)
{
    SNode *st = NULL;
    double a, b;
    for (const char *p = expr; *p; p++) {
        if (isspace((unsigned char)*p)) continue;
        if (isdigit((unsigned char)*p)) {
            double v = 0;
            while (isdigit((unsigned char)*p)) v = v * 10 + (*p++ - '0');
            p--;
            push(&st, v);
        } else {
            if (!pop(&st, &b) || !pop(&st, &a)) { while (pop(&st, &a)) {} return 0; }
            switch (*p) {
            case '+': push(&st, a + b); break;
            case '-': push(&st, a - b); break;
            case '*': push(&st, a * b); break;
            case '/': push(&st, a / b); break;
            default: while (pop(&st, &a)) {} return 0;
            }
        }
    }
    int ok = pop(&st, result) && st == NULL;
    while (pop(&st, &a)) {}
    return ok;
}

int main(void)
{
    const char *exprs[] = {"3 4 2 * +", "5 1 2 + 4 * + 3 -", "10 2 8 * + 3 -", "2 +"};
    for (int i = 0; i < 4; i++) {
        double r;
        if (eval_postfix(exprs[i], &r)) printf("%-20s = %g\n", exprs[i], r);
        else                            printf("%-20s : invalid expression\n", exprs[i]);
    }
    return 0;
}
