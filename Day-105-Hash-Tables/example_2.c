/* Day 105 · Hash Tables
 * Open addressing with linear probing: counting words
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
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
