/* Day 104 · Heaps, Priority Queues and Heap Sort
 * A max-heap priority queue for fault alarms
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>
#include <string.h>

#define MAX 32

typedef struct { int priority; char text[40]; } Alarm;
typedef struct { Alarm a[MAX]; int n; } Heap;

void swap(Alarm *x, Alarm *y) { Alarm t = *x; *x = *y; *y = t; }

void push(Heap *h, int priority, const char *text)
{
    if (h->n == MAX) return;
    int i = h->n++;
    h->a[i].priority = priority;
    snprintf(h->a[i].text, sizeof h->a[i].text, "%s", text);
    while (i > 0 && h->a[(i - 1) / 2].priority < h->a[i].priority) {    /* sift up */
        swap(&h->a[i], &h->a[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

int pop(Heap *h, Alarm *out)
{
    if (h->n == 0) return 0;
    *out = h->a[0];
    h->a[0] = h->a[--h->n];
    int i = 0;
    for (;;) {                                                            /* sift down */
        int l = 2 * i + 1, r = l + 1, big = i;
        if (l < h->n && h->a[l].priority > h->a[big].priority) big = l;
        if (r < h->n && h->a[r].priority > h->a[big].priority) big = r;
        if (big == i) break;
        swap(&h->a[i], &h->a[big]);
        i = big;
    }
    return 1;
}

int main(void)
{
    Heap h = {.n = 0};
    push(&h, 2, "low oil level in transformer T2");
    push(&h, 9, "EARTH FAULT on feeder F4");
    push(&h, 5, "over-temperature in panel P1");
    push(&h, 1, "door open in substation");
    push(&h, 7, "overcurrent on feeder F1");

    Alarm a;
    printf("Handling alarms by priority:\n");
    while (pop(&h, &a)) printf("  [%d] %s\n", a.priority, a.text);
    return 0;
}
