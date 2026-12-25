/* Day 071 · typedef: Creating Type Aliases
 * typedef with linked structures and function pointers
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

typedef struct Node Node;          /* forward typedef */
struct Node {
    int data;
    Node *next;                    /* now we can write Node instead of struct Node */
};

typedef int (*Predicate)(int);     /* a type for "function taking int, returning int" */

int is_positive(int x) { return x > 0; }
int is_multiple_of_3(int x) { return x % 3 == 0; }

int count(const Node *head, Predicate test)
{
    int n = 0;
    for (const Node *p = head; p; p = p->next)
        if (test(p->data)) n++;
    return n;
}

int main(void)
{
    Node n4 = {-6, NULL}, n3 = {9, &n4}, n2 = {-2, &n3}, n1 = {12, &n2};
    Predicate tests[] = {is_positive, is_multiple_of_3};
    const char *names[] = {"positive", "multiple of 3"};
    for (int i = 0; i < 2; i++)
        printf("%s: %d\n", names[i], count(&n1, tests[i]));
    return 0;
}
