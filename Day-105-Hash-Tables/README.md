# Day 105 · Hash Tables

_Data Structures in C_

## Fast lookup by key
A **hash table** stores key–value pairs and finds a key in **O(1) on average**. A **hash function** turns the key (e.g. a string) into an index of an array of **buckets**.

## Collisions
Two keys can get the same index. Two classic solutions:
- **Separate chaining**: each bucket holds a linked list of the entries that hash there.
- **Open addressing**: if the slot is taken, try the next one (linear probing), or other probe sequences.

## Load factor
α = entries / buckets. Keep α below ~0.75 (open addressing) or ~1–2 (chaining); when it grows, **resize** (double the buckets and re-insert everything).

## A good string hash: djb2
```c
unsigned long hash = 5381;
while ((c = *s++)) hash = hash * 33 + c;
```

## Uses
Symbol tables in compilers, caches, counting word frequencies, database indexes, sets (fast "have I seen this?"), detecting duplicates, routing tables.

## Examples

### Example 1: A hash table with separate chaining: phone book  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUCKETS 8

typedef struct Entry { char name[24]; char phone[16]; struct Entry *next; } Entry;
typedef struct { Entry *bucket[BUCKETS]; int size; } Table;

unsigned long hash(const char *s)
{
    unsigned long h = 5381;
    for (; *s; s++) h = h * 33 + (unsigned char)*s;
    return h % BUCKETS;
}

void put(Table *t, const char *name, const char *phone)
{
    unsigned long i = hash(name);
    for (Entry *e = t->bucket[i]; e; e = e->next)
        if (strcmp(e->name, name) == 0) {             /* update an existing key */
            snprintf(e->phone, sizeof e->phone, "%s", phone);
            return;
        }
    Entry *e = malloc(sizeof *e);
    if (!e) exit(1);
    snprintf(e->name, sizeof e->name, "%s", name);
    snprintf(e->phone, sizeof e->phone, "%s", phone);
    e->next = t->bucket[i];                           /* insert at the head of the chain */
    t->bucket[i] = e;
    t->size++;
}

const char *get(const Table *t, const char *name)
{
    for (const Entry *e = t->bucket[hash(name)]; e; e = e->next)
        if (strcmp(e->name, name) == 0) return e->phone;
    return NULL;
}

void free_table(Table *t)
{
    for (int i = 0; i < BUCKETS; i++)
        for (Entry *e = t->bucket[i]; e; ) { Entry *n = e->next; free(e); e = n; }
}

int main(void)
{
    Table t = {{NULL}, 0};
    put(&t, "Electrical Office", "01744-233201");
    put(&t, "Hostel 5", "01744-233455");
    put(&t, "Library", "01744-233300");
    put(&t, "Medical Centre", "01744-233108");
    put(&t, "Training and Placement", "01744-233210");
    put(&t, "Library", "01744-233301");                /* update */

    const char *ask[] = {"Library", "Hostel 5", "Canteen"};
    for (int i = 0; i < 3; i++) {
        const char *p = get(&t, ask[i]);
        printf("%-10s : %s\n", ask[i], p ? p : "not found");
    }
    printf("\nBuckets (%d entries, load factor %.2f):\n", t.size, (double)t.size / BUCKETS);
    for (int i = 0; i < BUCKETS; i++) {
        printf("  [%d]", i);
        for (Entry *e = t.bucket[i]; e; e = e->next) printf(" -> %s", e->name);
        printf("\n");
    }
    free_table(&t);
    return 0;
}
```

### Example 2: Open addressing with linear probing: counting words  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define SIZE 64

typedef struct { char word[20]; int count; } Slot;

unsigned hash(const char *s) { unsigned h = 2166136261u; for (; *s; s++) h = (h ^ (unsigned char)*s) * 16777619u; return h; }  /* FNV-1a */

void add(Slot *t, const char *w)
{
    unsigned i = hash(w) % SIZE;
    while (t[i].count && strcmp(t[i].word, w) != 0)
        i = (i + 1) % SIZE;                       /* collision: try the next slot */
    if (!t[i].count) snprintf(t[i].word, sizeof t[i].word, "%s", w);
    t[i].count++;
}

int main(void)
{
    char text[] = "Power flows from the source to the load. The load draws power, and the source supplies the power.";
    Slot table[SIZE] = {{"", 0}};
    char word[20];
    int k = 0;
    for (char *p = text; ; p++) {
        if (isalpha((unsigned char)*p)) {
            if (k < 19) word[k++] = (char)tolower((unsigned char)*p);
        } else {
            if (k) { word[k] = '\0'; add(table, word); k = 0; }
            if (!*p) break;
        }
    }
    printf("words appearing more than once:\n");
    for (int i = 0; i < SIZE; i++)
        if (table[i].count > 1) printf("  %-8s %d\n", table[i].word, table[i].count);
    return 0;
}
```

### Example 3: Two-sum and first repeated element with a hash set  ([`example_3.c`](example_3.c))

```c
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
```

## Practice

1. Add `delete(Table *t, const char *name)` to the phone book.
2. Make the chained table resize itself when the load factor exceeds 1.
3. Check whether two strings are anagrams using a hash of letter counts.
4. Find the longest sequence of consecutive numbers in an unsorted array using a hash set.

---

[⬅ Day 104](../Day-104-Heaps-Priority-Queues-and-Heap-Sort/README.md) · [🏠 Home](../README.md) · [Day 106 ➡](../Day-106-Graphs-Representation-BFS-DFS-and-Shortest-Paths/README.md)
