/* Day 103 · Binary Trees and Binary Search Trees
 * Deleting from a BST and level-order traversal
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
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
