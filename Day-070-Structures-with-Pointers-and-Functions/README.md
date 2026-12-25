# Day 070 · Structures with Pointers and Functions

_Structures, Unions and Enums_

## Pointer to a structure and the arrow operator
```c
struct Student s;
struct Student *p = &s;
p->cgpa = 9.0;        // same as (*p).cgpa = 9.0
```
`p->member` is short for `(*p).member`. The parentheses are needed because `.` binds tighter than `*`.

## Passing structures to functions
| Way | Copies | Can change the original | Use |
|-----|--------|-------------------------|-----|
| by value: `void f(struct S s)` | the **whole** struct | no | small structs |
| by pointer: `void f(struct S *s)` | only an address (8 bytes) | yes | large structs, or when you want to modify |
| by const pointer: `void f(const struct S *s)` | only an address | no (enforced) | large structs, read-only — **the usual choice** |

## Returning structures
A function may return a struct by value (copied). For big structs, the caller can pass a pointer to fill.

## Dynamic structures
`struct Student *p = malloc(sizeof *p);` and `struct Student *arr = malloc(n * sizeof *arr);` — `arr[i].name` or `(arr + i)->name`.

## Self-referential structures
A struct can contain a **pointer to its own type**: `struct Node { int data; struct Node *next; };` — the basis of linked lists and trees (Data Structures phase).

## Examples

### Example 1: The arrow operator and functions taking struct pointers  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

struct Account {
    long number;
    char holder[30];
    double balance;
};

void deposit(struct Account *a, double amount)
{
    a->balance += amount;                /* changes the caller's struct */
}

int withdraw(struct Account *a, double amount)
{
    if (amount > a->balance) return 0;
    a->balance -= amount;
    return 1;
}

void print_account(const struct Account *a)   /* read-only, no copy */
{
    printf("A/c %ld  %-12s  Rs %.2f\n", a->number, a->holder, a->balance);
}

int main(void)
{
    struct Account acc = {1234567890L, "Meenakshi", 5000};
    struct Account *p = &acc;

    deposit(p, 2500);
    print_account(p);
    if (!withdraw(&acc, 10000)) printf("Withdrawal of 10000 refused\n");
    withdraw(&acc, 1200);
    print_account(&acc);
    printf("(*p).balance = %.2f, p->balance = %.2f\n", (*p).balance, p->balance);
    return 0;
}
```

### Example 2: By value vs. by pointer: copies and speed  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

struct Big {
    double samples[1000];        /* 8000 bytes */
    int count;
};

void reset_by_value(struct Big b)                     /* changes a copy */
{
    b.count = 0;
    printf("  inside reset_by_value the copy has count = %d\n", b.count);
}
void reset_by_pointer(struct Big *b)    { b->count = 0; }

double average(const struct Big *b)     /* const pointer: no copy, no changes */
{
    double s = 0;
    for (int i = 0; i < b->count; i++) s += b->samples[i];
    return b->count ? s / b->count : 0;
}

int main(void)
{
    static struct Big data;             /* static: too big for comfort on the stack */
    for (int i = 0; i < 10; i++) data.samples[i] = i * 1.5;
    data.count = 10;

    printf("sizeof(struct Big) = %zu bytes (copied on every by-value call)\n", sizeof data);
    printf("average = %.2f\n", average(&data));
    reset_by_value(data);
    printf("after reset_by_value: count = %d\n", data.count);
    reset_by_pointer(&data);
    printf("after reset_by_pointer: count = %d\n", data.count);
    return 0;
}
```

### Example 3: Structures on the heap and a self-referential struct  ([`example_3.c`](example_3.c))

```c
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
```

## Practice

1. Write `void read_student(struct Student *s)` and `void print_student(const struct Student *s)`.
2. Write `struct Point midpoint(const struct Point *a, const struct Point *b)`.
3. Allocate an array of n `struct Book` with malloc, fill it, sort it by price and free it.
4. Why is `*p.member` wrong? Write it correctly two ways.

---

[⬅ Day 069](../Day-069-Arrays-of-Structures-and-Nested-Structures/README.md) · [🏠 Home](../README.md) · [Day 071 ➡](../Day-071-typedef-Creating-Type-Aliases/README.md)
