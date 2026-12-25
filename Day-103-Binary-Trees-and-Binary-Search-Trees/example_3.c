/* Day 103 · Binary Trees and Binary Search Trees
 * An expression tree and a word-frequency BST
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Expr { char op; double value; struct Expr *l, *r; } Expr;

Expr *num(double v)                  { Expr *e = calloc(1, sizeof *e); if (!e) exit(1); e->value = v; return e; }
Expr *bin(char op, Expr *a, Expr *b) { Expr *e = calloc(1, sizeof *e); if (!e) exit(1); e->op = op; e->l = a; e->r = b; return e; }

double eval(const Expr *e)
{
    if (!e->op) return e->value;
    double a = eval(e->l), b = eval(e->r);       /* postorder: children first */
    switch (e->op) { case '+': return a + b; case '-': return a - b; case '*': return a * b; default: return a / b; }
}

void print_infix(const Expr *e)
{
    if (!e->op) { printf("%g", e->value); return; }
    printf("("); print_infix(e->l); printf(" %c ", e->op); print_infix(e->r); printf(")");
}

void free_expr(Expr *e) { if (e) { free_expr(e->l); free_expr(e->r); free(e); } }

typedef struct Word { char text[20]; int count; struct Word *l, *r; } Word;

Word *add_word(Word *w, const char *t)
{
    if (!w) { w = calloc(1, sizeof *w); if (!w) exit(1); snprintf(w->text, sizeof w->text, "%s", t); w->count = 1; return w; }
    int c = strcmp(t, w->text);
    if (c < 0) w->l = add_word(w->l, t); else if (c > 0) w->r = add_word(w->r, t); else w->count++;
    return w;
}

void print_words(const Word *w) { if (w) { print_words(w->l); printf("%s:%d ", w->text, w->count); print_words(w->r); } }
void free_words(Word *w) { if (w) { free_words(w->l); free_words(w->r); free(w); } }

int main(void)
{
    Expr *e = bin('*', bin('+', num(3), num(4)), bin('-', num(10), num(4)));   /* (3 + 4) * (10 - 4) */
    print_infix(e);
    printf(" = %g\n", eval(e));
    free_expr(e);

    char text[] = "the grid and the load and the generator meet the demand";
    Word *root = NULL;
    for (char *t = strtok(text, " "); t; t = strtok(NULL, " ")) root = add_word(root, t);
    print_words(root);
    printf("\n");
    free_words(root);
    return 0;
}
