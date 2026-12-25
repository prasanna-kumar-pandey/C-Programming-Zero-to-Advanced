/* Day 098 · Singly Linked Lists: Creating, Inserting and Traversing
 * Building a list: insert at the front, at the end and at a position
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node *new_node(int value)
{
    Node *n = malloc(sizeof *n);
    if (!n) { perror("malloc"); exit(1); }
    n->data = value;
    n->next = NULL;
    return n;
}

void push_front(Node **head, int value)
{
    Node *n = new_node(value);
    n->next = *head;
    *head = n;
}

void push_back(Node **head, int value)
{
    Node *n = new_node(value);
    if (*head == NULL) { *head = n; return; }
    Node *p = *head;
    while (p->next) p = p->next;          /* walk to the last node */
    p->next = n;
}

void insert_at(Node **head, int pos, int value)    /* pos 0 = front */
{
    if (pos == 0) { push_front(head, value); return; }
    Node *p = *head;
    for (int i = 0; p && i < pos - 1; i++) p = p->next;
    if (!p) { printf("position %d is out of range\n", pos); return; }
    Node *n = new_node(value);
    n->next = p->next;
    p->next = n;
}

void print(const Node *head)
{
    for (const Node *p = head; p; p = p->next) printf("%d -> ", p->data);
    printf("NULL\n");
}

void free_list(Node *head)
{
    while (head) {
        Node *next = head->next;          /* save before freeing */
        free(head);
        head = next;
    }
}

int main(void)
{
    Node *head = NULL;
    push_back(&head, 20);
    push_back(&head, 30);
    push_front(&head, 10);
    print(head);
    insert_at(&head, 2, 25);
    insert_at(&head, 0, 5);
    insert_at(&head, 10, 99);
    print(head);
    free_list(head);
    return 0;
}
