# Day 104 · Heaps, Priority Queues and Heap Sort

_Data Structures in C_

## Binary heap
A **complete binary tree** (filled level by level, left to right) stored in an **array**, where every parent is ≥ its children (**max-heap**) or ≤ (**min-heap**).
For the node at index i (0-based): left child `2i + 1`, right child `2i + 2`, parent `(i - 1) / 2`. No pointers needed!

| Operation | How | Time |
|-----------|-----|------|
| peek max/min | `a[0]` | O(1) |
| insert | add at the end, **sift up** (swap with the parent while bigger) | O(log n) |
| extract max/min | move the last element to the root, **sift down** | O(log n) |
| build a heap from n items | sift down from the last parent to the root | O(n) |

## Priority queue
"Serve the most important item first": task scheduling, Dijkstra's shortest path, event simulation, merging k sorted lists, top-k problems. A heap is the standard implementation.

## Heap sort
Build a max-heap, then repeatedly swap the root (maximum) to the end and sift down the rest. O(n log n) always, in place, not stable.

## Examples

### Example 1: A max-heap priority queue for fault alarms  ([`example_1.c`](example_1.c))

```c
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
```

### Example 2: Heap sort  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

void sift_down(int *a, int n, int i)
{
    for (;;) {
        int l = 2 * i + 1, r = l + 1, big = i;
        if (l < n && a[l] > a[big]) big = l;
        if (r < n && a[r] > a[big]) big = r;
        if (big == i) return;
        int t = a[i]; a[i] = a[big]; a[big] = t;
        i = big;
    }
}

void heap_sort(int *a, int n)
{
    for (int i = n / 2 - 1; i >= 0; i--)     /* build a max-heap in O(n) */
        sift_down(a, n, i);
    for (int end = n - 1; end > 0; end--) {
        int t = a[0]; a[0] = a[end]; a[end] = t;   /* largest to its final place */
        sift_down(a, end, 0);                       /* restore the heap on the rest */
    }
}

int main(void)
{
    int a[] = {29, 72, 98, 13, 87, 66, 52, 51, 36, 5};
    int n = 10;
    heap_sort(a, n);
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");
    return 0;
}
```

### Example 3: Top-k: the 3 largest loads with a min-heap of size k  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

void sift_down_min(double *h, int n, int i)
{
    for (;;) {
        int l = 2 * i + 1, r = l + 1, s = i;
        if (l < n && h[l] < h[s]) s = l;
        if (r < n && h[r] < h[s]) s = r;
        if (s == i) return;
        double t = h[i]; h[i] = h[s]; h[s] = t;
        i = s;
    }
}

int main(void)
{
    double loads[] = {42.1, 87.5, 13.2, 95.0, 61.7, 88.3, 20.4, 77.9, 91.2, 55.5};
    int n = 10, k = 3;
    double heap[3];
    int size = 0;
    for (int i = 0; i < n; i++) {
        if (size < k) {
            heap[size++] = loads[i];
            if (size == k)
                for (int j = k / 2 - 1; j >= 0; j--) sift_down_min(heap, k, j);
        } else if (loads[i] > heap[0]) {        /* bigger than the smallest of the top-k */
            heap[0] = loads[i];
            sift_down_min(heap, k, 0);
        }
    }
    printf("3 largest loads (unordered): %.1f %.1f %.1f\n", heap[0], heap[1], heap[2]);
    return 0;
}
```

## Practice

1. Turn the alarm heap into a min-heap (lowest number = most urgent).
2. Merge k sorted arrays using a min-heap.
3. Find the median of a stream of numbers with two heaps.
4. Check whether an array represents a max-heap.

---

[⬅ Day 103](../Day-103-Binary-Trees-and-Binary-Search-Trees/README.md) · [🏠 Home](../README.md) · [Day 105 ➡](../Day-105-Hash-Tables/README.md)
