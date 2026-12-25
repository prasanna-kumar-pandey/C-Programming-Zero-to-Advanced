/* Day 100 · Doubly Linked Lists and Circular Linked Lists
 * Browser history with back and forward
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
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
