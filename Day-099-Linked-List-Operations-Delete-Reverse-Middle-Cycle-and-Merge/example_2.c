/* Day 099 · Linked List Operations: Delete, Reverse, Middle, Cycle and Merge
 * Reverse, middle node and k-th from the end
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node { int data; struct Node *next; } Node;

Node *build(int n)
{
    Node *head = NULL;
    for (int i = n; i >= 1; i--) {
        Node *x = malloc(sizeof *x);
        if (!x) exit(1);
        x->data = i * 10;
        x->next = head;
        head = x;
    }
    return head;
}

void print(const Node *h) { for (; h; h = h->next) printf("%d ", h->data); printf("\n"); }

Node *reverse(Node *head)
{
    Node *prev = NULL;
    while (head) {
        Node *next = head->next;     /* remember the rest */
        head->next = prev;           /* turn the link around */
        prev = head;
        head = next;
    }
    return prev;
}

Node *middle(Node *head)
{
    Node *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

Node *kth_from_end(Node *head, int k)
{
    Node *lead = head;
    for (int i = 0; i < k; i++) { if (!lead) return NULL; lead = lead->next; }
    while (lead) { lead = lead->next; head = head->next; }
    return head;
}

int main(void)
{
    Node *head = build(7);
    print(head);
    printf("middle: %d, 2nd from end: %d\n", middle(head)->data, kth_from_end(head, 2)->data);
    head = reverse(head);
    print(head);
    while (head) { Node *n = head->next; free(head); head = n; }
    return 0;
}
