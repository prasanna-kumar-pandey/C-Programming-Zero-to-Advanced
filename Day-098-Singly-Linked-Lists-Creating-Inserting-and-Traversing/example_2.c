/* Day 098 · Singly Linked Lists: Creating, Inserting and Traversing
 * Counting, searching, sum and max in a list
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node { int data; struct Node *next; } Node;

Node *push_front(Node *head, int v)          /* returns the new head */
{
    Node *n = malloc(sizeof *n);
    if (!n) exit(1);
    n->data = v;
    n->next = head;
    return n;
}

int length(const Node *h)                    { int n = 0; for (; h; h = h->next) n++; return n; }
int length_rec(const Node *h)                { return h ? 1 + length_rec(h->next) : 0; }
const Node *find(const Node *h, int key)     { for (; h; h = h->next) if (h->data == key) return h; return NULL; }

int main(void)
{
    Node *head = NULL;
    int values[] = {14, 3, 27, 8, 19};
    for (int i = 0; i < 5; i++) head = push_front(head, values[i]);

    int sum = 0, max = head->data;
    for (Node *p = head; p; p = p->next) {
        sum += p->data;
        if (p->data > max) max = p->data;
    }
    printf("length %d (recursive %d), sum %d, max %d\n", length(head), length_rec(head), sum, max);
    printf("find 8: %s, find 50: %s\n", find(head, 8) ? "found" : "not found", find(head, 50) ? "found" : "not found");

    while (head) { Node *n = head->next; free(head); head = n; }
    return 0;
}
