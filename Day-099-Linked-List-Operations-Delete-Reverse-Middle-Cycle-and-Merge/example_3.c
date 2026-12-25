/* Day 099 · Linked List Operations: Delete, Reverse, Middle, Cycle and Merge
 * Cycle detection and merging two sorted lists
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node { int data; struct Node *next; } Node;

int has_cycle(const Node *head)
{
    const Node *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return 1;          /* they meet only inside a loop */
    }
    return 0;
}

Node *merge(Node *a, Node *b)
{
    Node dummy = {0, NULL}, *tail = &dummy;
    while (a && b) {
        if (a->data <= b->data) { tail->next = a; a = a->next; }
        else                    { tail->next = b; b = b->next; }
        tail = tail->next;
    }
    tail->next = a ? a : b;                  /* attach what is left */
    return dummy.next;
}

int main(void)
{
    Node n[5];
    for (int i = 0; i < 5; i++) { n[i].data = i; n[i].next = (i < 4) ? &n[i + 1] : NULL; }
    printf("straight list has a cycle: %d\n", has_cycle(&n[0]));
    n[4].next = &n[2];                       /* make a loop: 4 -> 2 */
    printf("after linking 4 -> 2 it has a cycle: %d\n", has_cycle(&n[0]));

    Node a[3] = {{1, &a[1]}, {4, &a[2]}, {9, NULL}};
    Node b[4] = {{2, &b[1]}, {3, &b[2]}, {7, &b[3]}, {12, NULL}};
    printf("merged:");
    for (Node *p = merge(&a[0], &b[0]); p; p = p->next) printf(" %d", p->data);
    printf("\n");
    return 0;
}
