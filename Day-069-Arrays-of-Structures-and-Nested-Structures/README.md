# Day 069 · Arrays of Structures and Nested Structures

_Structures, Unions and Enums_

## Array of structures
```c
struct Student class[60];          // 60 students
class[3].cgpa = 8.2;               // element 3, member cgpa
```
Very common: it is a table where each element is a row (a record) and each member is a column.

## Nested structures
A structure can contain another structure:
```c
struct Date { int d, m, y; };
struct Employee {
    char name[30];
    struct Date joined;             // nested
};
e.joined.y = 2024;                  // chain the dots
```

## Sorting and searching records
Sort an array of structs by any member (with qsort and a comparator, or your own sort): **swap whole structs** (`struct Student t = a[i]; a[i] = a[j]; a[j] = t;`).

## Examples

### Example 1: A class register: array of structures  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

struct Student {
    int roll;
    char name[20];
    int marks[3];
    double percent;
};

int main(void)
{
    struct Student cls[5] = {
        {1, "Aditya", {78, 85, 92}, 0},
        {2, "Bhumi",  {91, 88, 95}, 0},
        {3, "Chetan", {55, 62, 48}, 0},
        {4, "Deepa",  {82, 79, 88}, 0},
        {5, "Eshan",  {35, 41, 39}, 0},
    };
    int n = sizeof cls / sizeof cls[0];

    for (int i = 0; i < n; i++) {
        int total = 0;
        for (int s = 0; s < 3; s++) total += cls[i].marks[s];
        cls[i].percent = total / 3.0;
    }

    int top = 0;
    printf("%-4s %-8s %6s  %s\n", "Roll", "Name", "Pct", "Result");
    for (int i = 0; i < n; i++) {
        printf("%-4d %-8s %6.2f  %s\n", cls[i].roll, cls[i].name, cls[i].percent,
               cls[i].percent >= 40 ? "PASS" : "FAIL");
        if (cls[i].percent > cls[top].percent) top = i;
    }
    printf("Topper: %s (%.2f%%)\n", cls[top].name, cls[top].percent);
    return 0;
}
```

### Example 2: Nested structures: employee with dates and an address  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

struct Date { int d, m, y; };
struct Address { char city[20]; char state[20]; int pin; };
struct Employee {
    int id;
    char name[25];
    struct Date dob;
    struct Date joined;
    struct Address addr;
    double salary;
};

int years_between(struct Date a, struct Date b)
{
    int years = b.y - a.y;
    if (b.m < a.m || (b.m == a.m && b.d < a.d)) years--;
    return years;
}

int main(void)
{
    struct Employee e = {
        .id = 7, .name = "Ritu Sharma",
        .dob = {14, 8, 1990}, .joined = {1, 7, 2018},
        .addr = {"Kurukshetra", "Haryana", 136119},
        .salary = 85000
    };
    struct Date today = {26, 11, 2025};

    printf("%s (id %d)\n", e.name, e.id);
    printf("born %02d/%02d/%d, age %d\n", e.dob.d, e.dob.m, e.dob.y, years_between(e.dob, today));
    printf("joined %02d/%02d/%d, service %d years\n", e.joined.d, e.joined.m, e.joined.y, years_between(e.joined, today));
    printf("lives in %s, %s - %d\n", e.addr.city, e.addr.state, e.addr.pin);
    return 0;
}
```

### Example 3: Sorting records with qsort and searching by name  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Product { int code; char name[20]; double price; int stock; };

int by_price(const void *a, const void *b)
{
    const struct Product *x = a, *y = b;
    return (x->price > y->price) - (x->price < y->price);
}

int by_name(const void *a, const void *b)
{
    const struct Product *x = a, *y = b;
    return strcmp(x->name, y->name);
}

int main(void)
{
    struct Product items[] = {
        {101, "MCB 32A", 450, 40}, {102, "LED 9W", 80, 300},
        {103, "Fan", 1900, 12}, {104, "Meter", 1200, 25}, {105, "Cable", 2600, 15},
    };
    int n = sizeof items / sizeof items[0];

    qsort(items, n, sizeof items[0], by_price);
    printf("By price:\n");
    for (int i = 0; i < n; i++)
        printf("  %-8s %7.2f\n", items[i].name, items[i].price);

    qsort(items, n, sizeof items[0], by_name);
    struct Product key = {0, "Meter", 0, 0};
    struct Product *found = bsearch(&key, items, n, sizeof items[0], by_name);
    if (found)
        printf("Found %s: code %d, stock %d, value %.2f\n", found->name, found->code, found->stock,
               found->price * found->stock);
    return 0;
}
```

## Practice

1. Store 5 cricket players (name, matches, runs) and print the one with the best average.
2. Sort an array of students by CGPA (descending) and then by name for equal CGPA.
3. Add a nested `struct Date` for the date of birth and print students born in 2005.
4. Count the products whose stock is below 20.

---

[⬅ Day 068](../Day-068-Structures-Grouping-Related-Data/README.md) · [🏠 Home](../README.md) · [Day 070 ➡](../Day-070-Structures-with-Pointers-and-Functions/README.md)
