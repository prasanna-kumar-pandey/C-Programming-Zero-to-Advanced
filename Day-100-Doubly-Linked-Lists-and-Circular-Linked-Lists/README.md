# Day 100 · Doubly Linked Lists and Circular Linked Lists

_Data Structures in C_

## Doubly linked list
Each node has **next** and **prev** pointers:
```
NULL ← [prev|10|next] ⇄ [prev|20|next] ⇄ [prev|30|next] → NULL
```
- Can be traversed **both ways**.
- Deleting a node is O(1) when you have a pointer to it (no need to find the previous node).
- Costs one more pointer per node, and every insert/delete updates more links.
Used for: browser back/forward history, undo/redo, LRU caches, music playlists.

## Circular linked list
The last node points back to the **first** instead of NULL. There is no end: loop with a `do { } while (p != head)`.
Used for: round-robin scheduling (CPU, players' turns), circular buffers, repeating playlists. Keeping a pointer to the **last** node gives O(1) access to both the last and the first (`last->next`).

## Careful
Updating links in the right order is everything. Draw boxes and arrows on paper before coding.

## Examples

### Example 1: A doubly linked list: insert, delete and traverse both ways  ([`example_1.c`](example_1.c))

```c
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
```

### Example 2: Browser history with back and forward  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Page { char url[40]; struct Page *prev, *next; } Page;

Page *visit(Page *current, const char *url)
{
    while (current && current->next) {              /* visiting a new page drops the forward history */
        Page *f = current->next;
        current->next = f->next;
        free(f);
    }
    Page *p = calloc(1, sizeof *p);
    if (!p) exit(1);
    snprintf(p->url, sizeof p->url, "%s", url);
    p->prev = current;
    if (current) current->next = p;
    printf("visit   -> %s\n", p->url);
    return p;
}

Page *back(Page *c)    { if (c->prev) c = c->prev; printf("back    -> %s\n", c->url); return c; }
Page *forward(Page *c) { if (c->next) c = c->next; printf("forward -> %s\n", c->url); return c; }

int main(void)
{
    Page *cur = visit(NULL, "nitkkr.ac.in");
    cur = visit(cur, "nitkkr.ac.in/ee");
    cur = visit(cur, "nitkkr.ac.in/ee/labs");
    cur = back(cur);
    cur = back(cur);
    cur = forward(cur);
    cur = visit(cur, "github.com");          /* forward history is cleared */
    cur = forward(cur);                      /* nothing forward: stays */

    while (cur->prev) cur = cur->prev;       /* free everything */
    while (cur) { Page *n = cur->next; free(cur); cur = n; }
    return 0;
}
```

### Example 3: Circular list: round-robin scheduling and the Josephus problem  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct CNode { int id; int remaining; struct CNode *next; } CNode;

int main(void)
{
    /* Round robin: each process gets a time slice of 3 units in turn */
    int burst[] = {5, 8, 2, 6};
    CNode *last = NULL;
    for (int i = 0; i < 4; i++) {
        CNode *n = malloc(sizeof *n);
        if (!n) return 1;
        n->id = i + 1;
        n->remaining = burst[i];
        if (!last) n->next = n;                 /* one node points to itself */
        else { n->next = last->next; last->next = n; }
        last = n;
    }
    int time = 0;
    CNode *prev = last, *cur = last->next;
    while (cur) {
        int run = cur->remaining < 3 ? cur->remaining : 3;
        time += run;
        cur->remaining -= run;
        if (cur->remaining == 0) {
            printf("t=%2d: process P%d finished\n", time, cur->id);
            if (cur == prev) { free(cur); cur = NULL; break; }   /* it was the last one */
            prev->next = cur->next;
            free(cur);
            cur = prev->next;
        } else {
            prev = cur;
            cur = cur->next;
        }
    }

    /* Josephus: n people in a circle, every k-th is removed */
    int n = 7, k = 3;
    CNode *tail = NULL;
    for (int i = 1; i <= n; i++) {
        CNode *x = malloc(sizeof *x);
        if (!x) return 1;
        x->id = i;
        if (!tail) x->next = x; else { x->next = tail->next; tail->next = x; }
        tail = x;
    }
    printf("Josephus (n=7, k=3) removal order:");
    CNode *p = tail;
    while (p->next != p) {
        for (int i = 1; i < k; i++) p = p->next;
        CNode *out = p->next;
        printf(" %d", out->id);
        p->next = out->next;
        free(out);
    }
    printf("; survivor: %d\n", p->id);
    free(p);
    return 0;
}
```

## Practice

1. Add `insert_after(DList *l, DNode *n, int v)` to the doubly linked list.
2. Reverse a doubly linked list by swapping prev and next of every node.
3. Implement a music playlist with next/previous that wraps around (circular doubly linked list).
4. Count the nodes of a circular list.

---

[⬅ Day 099](../Day-099-Linked-List-Operations-Delete-Reverse-Middle-Cycle-and-Merge/README.md) · [🏠 Home](../README.md) · [Day 101 ➡](../Day-101-Stacks-Array-and-Linked-Implementations-and-Applications/README.md)
