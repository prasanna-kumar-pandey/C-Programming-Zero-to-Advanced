# Day 098 · Singly Linked Lists: Creating, Inserting and Traversing

_Data Structures in C_

## What is a linked list?
A chain of **nodes** created with malloc. Each node holds data and a pointer to the **next** node; the last node points to NULL. The list is reached through a pointer to the first node: the **head**.
```
head → [10 | •] → [20 | •] → [30 | NULL]
```
```c
typedef struct Node {
    int data;
    struct Node *next;
} Node;
```

## Array vs. linked list
| | Array | Linked list |
|---|---|---|
| Size | fixed (or realloc) | grows and shrinks node by node |
| Access to the i-th element | O(1) | O(n): follow the links |
| Insert/delete at the front | O(n) shifting | **O(1)** |
| Memory | compact | extra pointer per node, scattered |

## Insert operations
- **At the front**: new->next = head; head = new. O(1).
- **At the end**: walk to the last node, last->next = new. O(n) (O(1) if you keep a tail pointer).
- **After a given node / at position k**: new->next = prev->next; prev->next = new.

To change `head` inside a function, pass `Node **head` (pointer to the head pointer) or return the new head.

Always **free every node** when done (walk the list, saving `next` before freeing).

## Examples

### Example 1: Building a list: insert at the front, at the end and at a position  ([`example_1.c`](example_1.c))

```c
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
```

### Example 2: Counting, searching, sum and max in a list  ([`example_2.c`](example_2.c))

```c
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
```

### Example 3: A sorted linked list of student records  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Student {
    int roll;
    char name[20];
    struct Student *next;
} Student;

void insert_sorted(Student **head, int roll, const char *name)   /* keeps the list sorted by roll */
{
    Student *s = malloc(sizeof *s);
    if (!s) exit(1);
    s->roll = roll;
    snprintf(s->name, sizeof s->name, "%s", name);

    Student **link = head;                    /* pointer to the link we may change */
    while (*link && (*link)->roll < roll)
        link = &(*link)->next;
    s->next = *link;
    *link = s;
}

int main(void)
{
    Student *head = NULL;
    insert_sorted(&head, 42, "Meera");
    insert_sorted(&head, 7, "Arjun");
    insert_sorted(&head, 23, "Sana");
    insert_sorted(&head, 1, "Dev");
    insert_sorted(&head, 30, "Tara");

    for (Student *p = head; p; p = p->next) printf("%3d %s\n", p->roll, p->name);
    while (head) { Student *n = head->next; free(head); head = n; }
    return 0;
}
```

## Practice

1. Build a list from 10 numbers typed by the user and print it in order.
2. Write `int get_at(const Node *head, int k)` that returns the k-th element.
3. Keep a `tail` pointer so that `push_back` becomes O(1).
4. Print a list in reverse order using recursion (without changing it).

---

[⬅ Day 097](../Day-097-Complexity-Analysis-Big-O-Notation/README.md) · [🏠 Home](../README.md) · [Day 099 ➡](../Day-099-Linked-List-Operations-Delete-Reverse-Middle-Cycle-and-Merge/README.md)
