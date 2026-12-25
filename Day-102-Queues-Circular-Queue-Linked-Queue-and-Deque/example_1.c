/* Day 102 · Queues: Circular Queue, Linked Queue and Deque
 * A circular queue (ring buffer) for sensor samples
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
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
