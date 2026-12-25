# Day 068 · Structures: Grouping Related Data

_Structures, Unions and Enums_

## Why structures?
An array holds many values of **one** type. A **structure** groups values of **different** types that belong together: a student has a roll number (int), a name (string) and a CGPA (double).

```c
struct Student {          // a new type: "struct Student"
    int roll;             // members (fields)
    char name[30];
    double cgpa;
};                        // <- semicolon!

struct Student s1 = {62, "Prasanna", 8.7};          // initialize in order
struct Student s2 = {.cgpa = 9.1, .roll = 15, .name = "Asha"};  // designated (C99), any order
s1.cgpa = 8.9;            // access with the dot operator
```

## Rules
- Defining the struct creates a **type** (a template); no memory is used until you declare a variable.
- Members are accessed with `.` (with a pointer: `->`, next days).
- Structures **can be assigned** as a whole (`s2 = s1;` copies every member, even arrays inside!) and passed to / returned from functions.
- Structures **cannot be compared** with `==`: compare member by member.
- Uninitialized members of a partially initialized struct are 0.
- `sizeof(struct Student)` may be larger than the sum of the members (padding: see the alignment lesson).

## Examples

### Example 1: Defining, initializing and using a structure  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <string.h>

struct Student {
    int roll;
    char name[30];
    char branch[10];
    double cgpa;
};

int main(void)
{
    struct Student s1 = {62, "Prasanna", "EE", 8.7};
    struct Student s2 = {.name = "Asha", .cgpa = 9.1, .roll = 15};   /* branch becomes "" */

    strcpy(s2.branch, "CSE");             /* arrays inside need strcpy */
    s1.cgpa += 0.2;

    printf("%-4s %-10s %-6s %s\n", "Roll", "Name", "Branch", "CGPA");
    printf("%-4d %-10s %-6s %.2f\n", s1.roll, s1.name, s1.branch, s1.cgpa);
    printf("%-4d %-10s %-6s %.2f\n", s2.roll, s2.name, s2.branch, s2.cgpa);
    printf("sizeof(struct Student) = %zu bytes\n", sizeof(struct Student));
    return 0;
}
```

### Example 2: Reading a structure from input, copying and comparing  ([`example_2.c`](example_2.c))

```c
// Input: 101 Kavya 87.5
#include <stdio.h>
#include <string.h>

struct Reading {
    int meter_id;
    char area[20];
    double kwh;
};

int same_reading(struct Reading a, struct Reading b)    /* no == for structs */
{
    return a.meter_id == b.meter_id && strcmp(a.area, b.area) == 0 && a.kwh == b.kwh;
}

int main(void)
{
    struct Reading r;
    printf("Meter id, area, kWh: ");
    if (scanf("%d %19s %lf", &r.meter_id, r.area, &r.kwh) != 3) return 1;

    struct Reading backup = r;                 /* whole struct copied, including the array */
    r.kwh = 90.0;
    printf("\ncurrent: %d %s %.1f kWh\n", r.meter_id, r.area, r.kwh);
    printf("backup : %d %s %.1f kWh\n", backup.meter_id, backup.area, backup.kwh);
    printf("same? %s\n", same_reading(r, backup) ? "yes" : "no");
    return 0;
}
```

### Example 3: Structures for points, rectangles and complex numbers  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <math.h>

struct Point { double x, y; };
struct Complex { double re, im; };

double distance(struct Point a, struct Point b)
{
    return hypot(b.x - a.x, b.y - a.y);
}

struct Complex c_mul(struct Complex a, struct Complex b)    /* returning a struct */
{
    struct Complex r = {a.re * b.re - a.im * b.im, a.re * b.im + a.im * b.re};
    return r;
}

int main(void)
{
    struct Point p = {1, 2}, q = {4, 6};
    printf("distance = %.2f\n", distance(p, q));

    struct Complex v = {230, 0};            /* voltage phasor */
    struct Complex y = {0.02, -0.015};      /* admittance in siemens */
    struct Complex i = c_mul(v, y);         /* I = V * Y */
    printf("I = %.2f %+.2fj A, |I| = %.2f A, angle = %.1f deg\n",
           i.re, i.im, hypot(i.re, i.im), atan2(i.im, i.re) * 180 / acos(-1.0));
    return 0;
}
```

## Practice

1. Define `struct Book` (title, author, price, pages) and print two books.
2. Define `struct Time {int h, m, s;}` and write a function that adds two times.
3. Write a function that compares two `struct Point` values for equality.
4. Print `sizeof` of a struct with a `char`, an `int` and a `char`. Is it 6?

---

[⬅ Day 067](../Day-067-Memory-Layout-Memory-Leaks-and-Debugging-Memory-Errors/README.md) · [🏠 Home](../README.md) · [Day 069 ➡](../Day-069-Arrays-of-Structures-and-Nested-Structures/README.md)
