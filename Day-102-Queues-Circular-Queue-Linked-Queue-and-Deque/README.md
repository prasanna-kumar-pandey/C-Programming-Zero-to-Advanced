# Day 102 · Queues: Circular Queue, Linked Queue and Deque

_Data Structures in C_

## Queue: First In, First Out (FIFO)
Like a line at a ticket counter: add at the **rear** (**enqueue**), remove from the **front** (**dequeue**). Both O(1).

## Circular queue with an array
A simple array queue wastes the space in front after dequeues. A **circular queue** wraps around with `%`:
```c
rear = (rear + 1) % CAP;   items[rear] = x;     // enqueue
x = items[front]; front = (front + 1) % CAP;    // dequeue
```
Keep a `count` to tell full from empty. This is the **ring buffer** used for UART receive buffers, audio, and logging in embedded systems.

## Linked queue
Keep pointers to the **front** and the **rear** node: enqueue at the rear, dequeue at the front.

## Variants
| Variant | Description |
|---------|-------------|
| **Deque** (double-ended queue) | insert/remove at both ends |
| **Priority queue** | the element with the highest priority leaves first (usually a heap: next topic) |

## Applications
Printer and task queues, CPU scheduling, BFS in graphs, buffering data between a producer and a consumer, simulations (bank counter).

## Examples

### Example 1: A circular queue (ring buffer) for sensor samples  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <stdbool.h>

#define CAP 5

typedef struct { int items[CAP]; int front, rear, count; } Queue;

void init(Queue *q)                { q->front = 0; q->rear = -1; q->count = 0; }
bool is_full(const Queue *q)       { return q->count == CAP; }
bool is_empty(const Queue *q)      { return q->count == 0; }

bool enqueue(Queue *q, int x)
{
    if (is_full(q)) return false;
    q->rear = (q->rear + 1) % CAP;          /* wrap around */
    q->items[q->rear] = x;
    q->count++;
    return true;
}

bool dequeue(Queue *q, int *x)
{
    if (is_empty(q)) return false;
    *x = q->items[q->front];
    q->front = (q->front + 1) % CAP;
    q->count--;
    return true;
}

void show(const Queue *q)
{
    printf("queue [%d]:", q->count);
    for (int i = 0, k = q->front; i < q->count; i++, k = (k + 1) % CAP) printf(" %d", q->items[k]);
    printf("\n");
}

int main(void)
{
    Queue q;
    init(&q);
    for (int s = 1; s <= 6; s++)
        if (!enqueue(&q, s * 100)) printf("queue full, sample %d dropped\n", s * 100);
    show(&q);
    int x;
    dequeue(&q, &x); printf("processed %d\n", x);
    dequeue(&q, &x); printf("processed %d\n", x);
    enqueue(&q, 700);                        /* uses the freed space at the start of the array */
    enqueue(&q, 800);
    show(&q);
    return 0;
}
```

### Example 2: A linked queue: simulating a ticket counter  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct QNode { int customer; int arrival; struct QNode *next; } QNode;
typedef struct { QNode *front, *rear; int size; } LQueue;

void enqueue(LQueue *q, int customer, int arrival)
{
    QNode *n = malloc(sizeof *n);
    if (!n) exit(1);
    n->customer = customer;
    n->arrival = arrival;
    n->next = NULL;
    if (q->rear) q->rear->next = n; else q->front = n;
    q->rear = n;
    q->size++;
}

int dequeue(LQueue *q, QNode *out)
{
    if (!q->front) return 0;
    QNode *n = q->front;
    *out = *n;
    q->front = n->next;
    if (!q->front) q->rear = NULL;
    free(n);
    q->size--;
    return 1;
}

int main(void)
{
    LQueue q = {NULL, NULL, 0};
    int arrivals[] = {0, 1, 1, 2, 6, 7};       /* minute when each customer arrives */
    int service = 2, clock = 0, total_wait = 0;
    for (int i = 0; i < 6; i++) enqueue(&q, i + 1, arrivals[i]);

    QNode c;
    while (dequeue(&q, &c)) {
        if (clock < c.arrival) clock = c.arrival;     /* counter idle until the customer arrives */
        int wait = clock - c.arrival;
        total_wait += wait;
        printf("customer %d: arrived %d, served at %d, waited %d min\n", c.customer, c.arrival, clock, wait);
        clock += service;
    }
    printf("average waiting time: %.2f min\n", total_wait / 6.0);
    return 0;
}
```

### Example 3: A deque, and the sliding-window maximum  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

#define CAP 64

typedef struct { int items[CAP]; int head, count; } Deque;

void push_back(Deque *d, int x)  { d->items[(d->head + d->count++) % CAP] = x; }
void push_front(Deque *d, int x) { d->head = (d->head - 1 + CAP) % CAP; d->items[d->head] = x; d->count++; }
int  pop_back(Deque *d)          { return d->items[(d->head + --d->count) % CAP]; }
int  pop_front(Deque *d)         { int x = d->items[d->head]; d->head = (d->head + 1) % CAP; d->count--; return x; }
int  front(const Deque *d)       { return d->items[d->head]; }
int  back(const Deque *d)        { return d->items[(d->head + d->count - 1) % CAP]; }

int main(void)
{
    Deque d = {{0}, 0, 0};
    push_back(&d, 2); push_back(&d, 3); push_front(&d, 1); push_front(&d, 0);
    printf("front %d, back %d, ", front(&d), back(&d));
    printf("pop_front %d, pop_back %d, left %d\n", pop_front(&d), pop_back(&d), d.count);

    /* Maximum load in every window of 3 hours, O(n) with a deque of indexes */
    int load[] = {12, 18, 9, 22, 15, 7, 30, 11};
    int n = 8, k = 3;
    Deque w = {{0}, 0, 0};
    printf("window maxima:");
    for (int i = 0; i < n; i++) {
        while (w.count && front(&w) <= i - k) pop_front(&w);          /* drop indexes outside the window */
        while (w.count && load[back(&w)] <= load[i]) pop_back(&w);    /* drop smaller values */
        push_back(&w, i);
        if (i >= k - 1) printf(" %d", load[front(&w)]);
    }
    printf("\n");
    return 0;
}
```

## Practice

1. Implement a queue using two stacks.
2. Make the circular queue overwrite the oldest sample when full (like a data logger).
3. Simulate a printer queue where each job has a number of pages and the printer prints 2 pages per minute.
4. Check whether a string is a palindrome using a deque.

---

[⬅ Day 101](../Day-101-Stacks-Array-and-Linked-Implementations-and-Applications/README.md) · [🏠 Home](../README.md) · [Day 103 ➡](../Day-103-Binary-Trees-and-Binary-Search-Trees/README.md)
