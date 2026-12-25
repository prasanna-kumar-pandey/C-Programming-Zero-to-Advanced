# Day 101 · Stacks: Array and Linked Implementations and Applications

_Data Structures in C_

## Stack: Last In, First Out (LIFO)
Like a pile of plates: you add (**push**) and remove (**pop**) only at the **top**.
| Operation | Does | Time |
|-----------|------|------|
| `push(x)` | put x on top | O(1) |
| `pop()` | remove and return the top | O(1) |
| `peek()` / `top()` | look at the top | O(1) |
| `is_empty()`, `is_full()` | checks | O(1) |
Errors: **underflow** (pop from an empty stack), **overflow** (push onto a full array stack).

## Implementations
- **Array**: `int items[MAX]; int top = -1;` — simple and fast, fixed capacity (or grow with realloc).
- **Linked list**: push/pop at the head — no fixed limit.

## Applications
- Function calls (the **call stack**), recursion
- **Undo** in editors
- **Balanced brackets** check: `{[()]}`
- **Expression conversion and evaluation**: infix `3 + 4 * 2` → postfix `3 4 2 * +` (Shunting-yard), evaluate postfix
- Backtracking (maze solving), reversing data, browser back button

## Examples

### Example 1: A stack with an array, and checking balanced brackets  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <stdbool.h>

#define MAX 100

typedef struct { char items[MAX]; int top; } Stack;

void init(Stack *s)               { s->top = -1; }
bool is_empty(const Stack *s)     { return s->top == -1; }
bool push(Stack *s, char c)       { if (s->top == MAX - 1) return false; s->items[++s->top] = c; return true; }
char pop(Stack *s)                { return is_empty(s) ? '\0' : s->items[s->top--]; }

bool balanced(const char *expr)
{
    Stack s;
    init(&s);
    for (; *expr; expr++) {
        char c = *expr;
        if (c == '(' || c == '[' || c == '{') {
            if (!push(&s, c)) return false;
        } else if (c == ')' || c == ']' || c == '}') {
            char open = pop(&s);
            if ((c == ')' && open != '(') || (c == ']' && open != '[') || (c == '}' && open != '{'))
                return false;
        }
    }
    return is_empty(&s);                  /* nothing may be left open */
}

int main(void)
{
    const char *tests[] = {"{a[b(c)d]e}", "(x + y] * z", "((1 + 2) * 3", "f(a[i], b{j})", ""};
    for (int i = 0; i < 5; i++)
        printf("%-16s -> %s\n", tests[i], balanced(tests[i]) ? "balanced" : "NOT balanced");
    return 0;
}
```

### Example 2: A linked stack and evaluating postfix expressions  ([`example_2.c`](example_2.c))

```c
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
```

### Example 3: Infix to postfix conversion (Shunting-yard algorithm)  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <ctype.h>
#include <string.h>

int precedence(char op)
{
    switch (op) { case '^': return 3; case '*': case '/': return 2; case '+': case '-': return 1; }
    return 0;
}

void to_postfix(const char *in, char *out)
{
    char stack[100];
    int top = -1, k = 0;
    for (; *in; in++) {
        char c = *in;
        if (isspace((unsigned char)c)) continue;
        if (isalnum((unsigned char)c)) {
            out[k++] = c;                                  /* operands go straight out */
        } else if (c == '(') {
            stack[++top] = c;
        } else if (c == ')') {
            while (top >= 0 && stack[top] != '(') out[k++] = stack[top--];
            top--;                                         /* discard '(' */
        } else {                                           /* operator */
            while (top >= 0 && stack[top] != '(' &&
                   (precedence(stack[top]) > precedence(c) ||
                    (precedence(stack[top]) == precedence(c) && c != '^')))   /* ^ is right-associative */
                out[k++] = stack[top--];
            stack[++top] = c;
        }
    }
    while (top >= 0) out[k++] = stack[top--];
    out[k] = '\0';
}

int main(void)
{
    const char *exprs[] = {"a + b * c", "(a + b) * c", "a * (b + c) / d - e", "a ^ b ^ c", "(A+B)*(C-D)/E"};
    for (int i = 0; i < 5; i++) {
        char post[100];
        to_postfix(exprs[i], post);
        printf("%-22s -> %s\n", exprs[i], post);
    }
    return 0;
}
```

## Practice

1. Make the array stack grow with realloc when it is full.
2. Reverse a string using a stack.
3. Combine infix-to-postfix and postfix evaluation into a calculator for numbers with several digits.
4. Implement "undo" for a list of text edits using a stack.
5. Find the next greater element for every element of an array using a stack.

---

[⬅ Day 100](../Day-100-Doubly-Linked-Lists-and-Circular-Linked-Lists/README.md) · [🏠 Home](../README.md) · [Day 102 ➡](../Day-102-Queues-Circular-Queue-Linked-Queue-and-Deque/README.md)
