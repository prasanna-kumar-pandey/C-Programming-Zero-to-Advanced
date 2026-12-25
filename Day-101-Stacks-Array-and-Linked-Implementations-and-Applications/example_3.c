/* Day 101 · Stacks: Array and Linked Implementations and Applications
 * Infix to postfix conversion (Shunting-yard algorithm)
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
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
