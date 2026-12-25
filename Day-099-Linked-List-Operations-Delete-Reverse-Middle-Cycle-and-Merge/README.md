# Day 099 · Linked List Operations: Delete, Reverse, Middle, Cycle and Merge

_Data Structures in C_

## Deleting
- **First node**: `tmp = head; head = head->next; free(tmp);`
- **A node with a given value**: find the node **before** it, link around it, free it.
- Using `Node **link` (pointer to the link) removes the special case for the head.

## Classic problems (interview favourites)
| Problem | Idea |
|---------|------|
| **Reverse** | three pointers: prev, cur, next — turn every link around |
| **Middle** | slow pointer moves 1, fast moves 2; when fast reaches the end, slow is in the middle |
| **Detect a cycle** | Floyd's tortoise and hare: if slow and fast meet, there is a loop |
| **k-th from the end** | move a pointer k steps ahead, then move both until the first reaches the end |
| **Merge two sorted lists** | compare heads, attach the smaller, advance |
| **Remove duplicates (sorted)** | compare each node with the next |
| **Palindrome list** | reverse the second half and compare |

## Examples

### Example 1: Deleting nodes (first, by value, all occurrences)  ([`example_1.c`](example_1.c))

```c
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
```

### Example 2: Reverse, middle node and k-th from the end  ([`example_2.c`](example_2.c))

```c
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
```

### Example 3: Cycle detection and merging two sorted lists  ([`example_3.c`](example_3.c))

```c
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
```

## Practice

1. Remove duplicates from a sorted linked list.
2. Check whether a linked list is a palindrome.
3. Find the node where a cycle begins (extension of Floyd's algorithm).
4. Sort a linked list with merge sort (split with slow/fast pointers, then merge).
5. Reverse a list recursively.

---

[⬅ Day 098](../Day-098-Singly-Linked-Lists-Creating-Inserting-and-Traversing/README.md) · [🏠 Home](../README.md) · [Day 100 ➡](../Day-100-Doubly-Linked-Lists-and-Circular-Linked-Lists/README.md)
