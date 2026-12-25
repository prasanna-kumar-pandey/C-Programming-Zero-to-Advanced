/* Day 099 · Linked List Operations: Delete, Reverse, Middle, Cycle and Merge
 * Deleting nodes (first, by value, all occurrences)
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node { int data; struct Node *next; } Node;

Node *from_array(const int *a, int n)
{
    Node *head = NULL, **tail = &head;
    for (int i = 0; i < n; i++) {
        Node *x = malloc(sizeof *x);
        if (!x) exit(1);
        x->data = a[i];
        x->next = NULL;
        *tail = x;
        tail = &x->next;
    }
    return head;
}

void print(const Node *h) { for (; h; h = h->next) printf("%d ", h->data); printf("\n"); }

int delete_first_value(Node **head, int key)
{
    for (Node **link = head; *link; link = &(*link)->next)
        if ((*link)->data == key) {
            Node *dead = *link;
            *link = dead->next;              /* bypass the node */
            free(dead);
            return 1;
        }
    return 0;
}

int delete_all(Node **head, int key)
{
    int count = 0;
    Node **link = head;
    while (*link) {
        if ((*link)->data == key) {
            Node *dead = *link;
            *link = dead->next;
            free(dead);
            count++;
        } else {
            link = &(*link)->next;
        }
    }
    return count;
}

int main(void)
{
    int a[] = {5, 8, 3, 8, 1, 8, 9};
    Node *head = from_array(a, 7);
    print(head);
    delete_first_value(&head, 5);            /* deleting the head needs no special code */
    print(head);
    printf("deleted %d eights\n", delete_all(&head, 8));
    print(head);
    while (head) { Node *n = head->next; free(head); head = n; }
    return 0;
}
