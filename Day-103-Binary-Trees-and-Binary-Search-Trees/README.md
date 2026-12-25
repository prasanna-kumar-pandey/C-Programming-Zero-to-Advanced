# Day 103 · Binary Trees and Binary Search Trees

_Data Structures in C_

## Trees
A **tree** is a hierarchy of nodes: one **root**, each node has **children**, nodes without children are **leaves**. In a **binary tree** each node has at most two children (left and right).
- **Height**: number of edges on the longest path from the root to a leaf.
- Uses: file systems, organisation charts, expression trees, decision trees, databases (B-trees), compilers.

## Traversals
| Traversal | Order | Use |
|-----------|-------|-----|
| **Inorder** | left, node, right | BST → **sorted order** |
| **Preorder** | node, left, right | copy a tree, prefix expressions |
| **Postorder** | left, right, node | delete/free a tree, postfix expressions |
| **Level order** | level by level (with a queue) | shortest paths, printing by levels |

## Binary Search Tree (BST)
For every node: all values in the **left** subtree are **smaller**, all values in the **right** subtree are **larger**.
- **Search, insert, delete**: O(h). Balanced tree: h ≈ log₂ n → O(log n). Inserting sorted data makes a "linked list" tree: h = n → O(n). Self-balancing trees (AVL, red-black) fix this.
- **Delete** cases: leaf (just remove), one child (replace by the child), two children (replace the value by the **inorder successor** = smallest in the right subtree, then delete that).

## Examples

### Example 1: BST: insert, search, traversals, height, min and max  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct TNode { int key; struct TNode *left, *right; } TNode;

TNode *insert(TNode *root, int key)
{
    if (!root) {
        TNode *n = malloc(sizeof *n);
        if (!n) exit(1);
        n->key = key;
        n->left = n->right = NULL;
        return n;
    }
    if (key < root->key)      root->left = insert(root->left, key);
    else if (key > root->key) root->right = insert(root->right, key);
    return root;                                /* duplicates are ignored */
}

const TNode *search(const TNode *r, int key)
{
    while (r && r->key != key) r = key < r->key ? r->left : r->right;
    return r;
}

void inorder(const TNode *r)   { if (r) { inorder(r->left); printf("%d ", r->key); inorder(r->right); } }
void preorder(const TNode *r)  { if (r) { printf("%d ", r->key); preorder(r->left); preorder(r->right); } }
void postorder(const TNode *r) { if (r) { postorder(r->left); postorder(r->right); printf("%d ", r->key); } }
int height(const TNode *r)     { if (!r) return -1; int a = height(r->left), b = height(r->right); return 1 + (a > b ? a : b); }
int count(const TNode *r)      { return r ? 1 + count(r->left) + count(r->right) : 0; }
void free_tree(TNode *r)       { if (r) { free_tree(r->left); free_tree(r->right); free(r); } }   /* postorder */

int main(void)
{
    int keys[] = {50, 30, 70, 20, 40, 60, 80, 35, 45, 65};
    TNode *root = NULL;
    for (int i = 0; i < 10; i++) root = insert(root, keys[i]);

    printf("inorder  : "); inorder(root);   printf(" (sorted!)\n");
    printf("preorder : "); preorder(root);  printf("\n");
    printf("postorder: "); postorder(root); printf("\n");
    printf("nodes %d, height %d\n", count(root), height(root));

    const TNode *p = root;
    while (p->left) p = p->left;
    const TNode *q = root;
    while (q->right) q = q->right;
    printf("min %d, max %d\n", p->key, q->key);
    printf("search 45: %s, search 55: %s\n", search(root, 45) ? "found" : "not found", search(root, 55) ? "found" : "not found");
    free_tree(root);
    return 0;
}
```

### Example 2: Deleting from a BST and level-order traversal  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct TNode { int key; struct TNode *left, *right; } TNode;

TNode *insert(TNode *r, int k)
{
    if (!r) { r = calloc(1, sizeof *r); if (!r) exit(1); r->key = k; return r; }
    if (k < r->key) r->left = insert(r->left, k); else if (k > r->key) r->right = insert(r->right, k);
    return r;
}

TNode *delete_key(TNode *r, int k)
{
    if (!r) return NULL;
    if (k < r->key) r->left = delete_key(r->left, k);
    else if (k > r->key) r->right = delete_key(r->right, k);
    else {
        if (!r->left || !r->right) {                 /* zero or one child */
            TNode *child = r->left ? r->left : r->right;
            free(r);
            return child;
        }
        TNode *succ = r->right;                      /* two children: inorder successor */
        while (succ->left) succ = succ->left;
        r->key = succ->key;
        r->right = delete_key(r->right, succ->key);
    }
    return r;
}

void level_order(TNode *root)
{
    TNode *queue[64];
    int head = 0, tail = 0;
    if (root) queue[tail++] = root;
    while (head < tail) {
        int level_size = tail - head;                /* nodes of the current level */
        for (int i = 0; i < level_size; i++) {
            TNode *n = queue[head++];
            printf("%d ", n->key);
            if (n->left) queue[tail++] = n->left;
            if (n->right) queue[tail++] = n->right;
        }
        printf("| ");
    }
    printf("\n");
}

void free_tree(TNode *r) { if (r) { free_tree(r->left); free_tree(r->right); free(r); } }

int main(void)
{
    int keys[] = {50, 30, 70, 20, 40, 60, 80, 65};
    TNode *root = NULL;
    for (int i = 0; i < 8; i++) root = insert(root, keys[i]);
    printf("levels          : "); level_order(root);
    root = delete_key(root, 20);  printf("delete 20 (leaf): "); level_order(root);
    root = delete_key(root, 60);  printf("delete 60 (1 ch): "); level_order(root);
    root = delete_key(root, 50);  printf("delete 50 (root): "); level_order(root);
    free_tree(root);
    return 0;
}
```

### Example 3: An expression tree and a word-frequency BST  ([`example_3.c`](example_3.c))

```c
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
```

## Practice

1. Count the leaves of a binary tree.
2. Check whether a binary tree is a valid BST (pass the allowed min and max down).
3. Find the lowest common ancestor of two keys in a BST.
4. Print the k smallest elements of a BST.
5. Insert the numbers 1 to 10 in order into a BST and print its height. Why is it so tall?

---

[⬅ Day 102](../Day-102-Queues-Circular-Queue-Linked-Queue-and-Deque/README.md) · [🏠 Home](../README.md) · [Day 104 ➡](../Day-104-Heaps-Priority-Queues-and-Heap-Sort/README.md)
