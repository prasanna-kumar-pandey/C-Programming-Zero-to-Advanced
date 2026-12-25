/* Day 105 · Hash Tables
 * A hash table with separate chaining: phone book
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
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
