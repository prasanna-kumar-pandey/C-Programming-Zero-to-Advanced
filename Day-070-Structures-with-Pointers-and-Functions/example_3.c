/* Day 070 · Structures with Pointers and Functions
 * Structures on the heap and a self-referential struct
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Sensor {
    int id;
    char type[16];
    double value;
};

struct Node {                      /* contains a pointer to its own type */
    int value;
    struct Node *next;
};

int main(void)
{
    int n = 3;
    struct Sensor *s = malloc(n * sizeof *s);
    if (!s) return 1;
    const char *types[] = {"voltage", "current", "temp"};
    for (int i = 0; i < n; i++) {
        s[i].id = 100 + i;
        strcpy(s[i].type, types[i]);
        (s + i)->value = 10.0 * (i + 1);        /* same as s[i].value */
    }
    for (int i = 0; i < n; i++)
        printf("sensor %d %-8s %.1f\n", s[i].id, s[i].type, s[i].value);
    free(s);

    struct Node c = {30, NULL}, b = {20, &c}, a = {10, &b};   /* a -> b -> c */
    printf("chain:");
    for (struct Node *p = &a; p != NULL; p = p->next)
        printf(" %d", p->value);
    printf("\n");
    return 0;
}
