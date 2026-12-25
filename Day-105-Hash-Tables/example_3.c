/* Day 105 · Hash Tables
 * Two-sum and first repeated element with a hash set
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <stdbool.h>

#define SIZE 101                        /* a prime number of slots */

typedef struct { int key; int value; bool used; } Item;

int find_slot(const Item *t, int key)
{
    int i = ((key % SIZE) + SIZE) % SIZE;              /* works for negative keys too */
    while (t[i].used && t[i].key != key) i = (i + 1) % SIZE;
    return i;
}

int main(void)
{
    int a[] = {14, 7, 31, 2, 19, 8, 25};
    int n = 7, target = 33;
    Item seen[SIZE] = {{0, 0, false}};
    for (int i = 0; i < n; i++) {                       /* O(n) instead of O(n^2) */
        int s = find_slot(seen, target - a[i]);
        if (seen[s].used) {
            printf("a[%d] + a[%d] = %d + %d = %d\n", seen[s].value, i, a[seen[s].value], a[i], target);
            break;
        }
        int slot = find_slot(seen, a[i]);
        seen[slot] = (Item){a[i], i, true};
    }

    int b[] = {5, 3, 9, 3, 5, 1};
    Item set[SIZE] = {{0, 0, false}};
    for (int i = 0; i < 6; i++) {
        int s = find_slot(set, b[i]);
        if (set[s].used) { printf("first repeated element: %d\n", b[i]); break; }
        set[s] = (Item){b[i], i, true};
    }
    return 0;
}
