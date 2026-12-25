/* Day 100 · Doubly Linked Lists and Circular Linked Lists
 * A doubly linked list: insert, delete and traverse both ways
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct DNode {
    int data;
    struct DNode *prev, *next;
} DNode;

typedef struct { DNode *head, *tail; int size; } DList;

void push_back(DList *l, int v)
{
    DNode *n = malloc(sizeof *n);
    if (!n) exit(1);
    n->data = v;
    n->next = NULL;
    n->prev = l->tail;
    if (l->tail) l->tail->next = n; else l->head = n;
    l->tail = n;
    l->size++;
}

void remove_node(DList *l, DNode *n)            /* O(1): no search for the previous node */
{
    if (n->prev) n->prev->next = n->next; else l->head = n->next;
    if (n->next) n->next->prev = n->prev; else l->tail = n->prev;
    free(n);
    l->size--;
}

void print_forward(const DList *l)  { for (DNode *p = l->head; p; p = p->next) printf("%d ", p->data); printf("\n"); }
void print_backward(const DList *l) { for (DNode *p = l->tail; p; p = p->prev) printf("%d ", p->data); printf("\n"); }

int main(void)
{
    DList l = {NULL, NULL, 0};
    for (int i = 1; i <= 6; i++) push_back(&l, i * 11);
    printf("forward : "); print_forward(&l);
    printf("backward: "); print_backward(&l);

    remove_node(&l, l.head);                 /* first */
    remove_node(&l, l.tail);                 /* last */
    remove_node(&l, l.head->next);           /* a middle node */
    printf("after 3 removals (size %d): ", l.size); print_forward(&l);

    while (l.head) remove_node(&l, l.head);
    return 0;
}
