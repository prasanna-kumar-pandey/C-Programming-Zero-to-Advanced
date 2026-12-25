/* Day 103 · Binary Trees and Binary Search Trees
 * BST: insert, search, traversals, height, min and max
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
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
