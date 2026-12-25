/* Day 098 · Singly Linked Lists: Creating, Inserting and Traversing
 * A sorted linked list of student records
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Student {
    int roll;
    char name[20];
    struct Student *next;
} Student;

void insert_sorted(Student **head, int roll, const char *name)   /* keeps the list sorted by roll */
{
    Student *s = malloc(sizeof *s);
    if (!s) exit(1);
    s->roll = roll;
    snprintf(s->name, sizeof s->name, "%s", name);

    Student **link = head;                    /* pointer to the link we may change */
    while (*link && (*link)->roll < roll)
        link = &(*link)->next;
    s->next = *link;
    *link = s;
}

int main(void)
{
    Student *head = NULL;
    insert_sorted(&head, 42, "Meera");
    insert_sorted(&head, 7, "Arjun");
    insert_sorted(&head, 23, "Sana");
    insert_sorted(&head, 1, "Dev");
    insert_sorted(&head, 30, "Tara");

    for (Student *p = head; p; p = p->next) printf("%3d %s\n", p->roll, p->name);
    while (head) { Student *n = head->next; free(head); head = n; }
    return 0;
}
