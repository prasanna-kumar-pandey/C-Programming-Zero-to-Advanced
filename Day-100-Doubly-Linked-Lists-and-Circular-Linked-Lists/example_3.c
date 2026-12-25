/* Day 100 · Doubly Linked Lists and Circular Linked Lists
 * Circular list: round-robin scheduling and the Josephus problem
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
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
