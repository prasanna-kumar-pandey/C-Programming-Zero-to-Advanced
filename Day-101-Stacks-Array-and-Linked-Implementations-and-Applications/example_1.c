/* Day 101 · Stacks: Array and Linked Implementations and Applications
 * A stack with an array, and checking balanced brackets
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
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
