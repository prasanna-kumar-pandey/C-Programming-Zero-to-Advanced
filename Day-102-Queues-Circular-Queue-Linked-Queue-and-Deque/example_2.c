/* Day 102 · Queues: Circular Queue, Linked Queue and Deque
 * A linked queue: simulating a ticket counter
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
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
