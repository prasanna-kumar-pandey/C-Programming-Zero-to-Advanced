/* Day 104 · Heaps, Priority Queues and Heap Sort
 * Top-k: the 3 largest loads with a min-heap of size k
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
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
