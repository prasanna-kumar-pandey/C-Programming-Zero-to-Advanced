/* Day 102 · Queues: Circular Queue, Linked Queue and Deque
 * A deque, and the sliding-window maximum
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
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
