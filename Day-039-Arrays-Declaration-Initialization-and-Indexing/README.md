# Day 039 · Arrays: Declaration, Initialization and Indexing

_Arrays_

## What is an array?
An **array** stores many values of the **same type** in **consecutive memory locations** under one name. Instead of `m1, m2, m3, …, m60` you write `int marks[60];`.

```c
int marks[5];                       // 5 ints: marks[0] ... marks[4] (garbage values)
int marks[5] = {90, 85, 77, 60, 95};
int marks[5] = {90, 85};            // rest become 0: {90, 85, 0, 0, 0}
int marks[5] = {0};                 // all zeros
int marks[]  = {1, 2, 3};           // size taken from the list: 3
int marks[10] = {[2] = 7, [9] = 1}; // designated initializers (C99)
```

## Indexing
- Indexes start at **0** and end at **size − 1**.
- `marks[i]` is the element at index i; it can be read and assigned.
- Number of elements: `sizeof marks / sizeof marks[0]`.

## No bounds checking!
C does **not** check `marks[5]` or `marks[-1]` for a 5-element array. Writing outside the array corrupts other memory (**buffer overflow**) — one of the most common and dangerous bugs in C. Keep loops as `for (i = 0; i < n; i++)`.

## Memory layout
For `int a[5]` starting at address 1000 (4-byte ints): `a[0]` at 1000, `a[1]` at 1004, … `a[i]` at `1000 + i * 4`. That is why access by index is instant (O(1)).

## Arrays cannot be assigned
`int b[5] = a;` or `b = a;` is an error: copy element by element (or with `memcpy`).

## Examples

### Example 1: Declare, fill, read and print an array  ([`example_1.c`](example_1.c))

```c
// Input: 78 92 65 88 71
#include <stdio.h>

#define N 5

int main(void)
{
    int marks[N];
    printf("Enter %d marks: ", N);
    for (int i = 0; i < N; i++)
        scanf("%d", &marks[i]);

    printf("\nIndex  Marks  Address\n");
    for (int i = 0; i < N; i++)
        printf("%5d  %5d  %p\n", i, marks[i], (void *)&marks[i]);

    marks[2] = 70;                      /* change one element */
    printf("After re-evaluation marks[2] = %d\n", marks[2]);
    printf("The array uses %zu bytes for %zu elements\n", sizeof marks, sizeof marks / sizeof marks[0]);
    return 0;
}
```

### Example 2: Ways to initialize an array  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

void show(const char *label, const int a[], int n)
{
    printf("%-28s:", label);
    for (int i = 0; i < n; i++)
        printf(" %d", a[i]);
    printf("\n");
}

int main(void)
{
    int full[5] = {10, 20, 30, 40, 50};
    int partial[5] = {7, 8};
    int zeros[5] = {0};
    int sized[] = {3, 1, 4, 1, 5, 9, 2, 6};
    int designated[6] = {[1] = 100, [4] = 400};

    show("full", full, 5);
    show("partial (rest are 0)", partial, 5);
    show("zeros", zeros, 5);
    show("size from list (8)", sized, (int)(sizeof sized / sizeof sized[0]));
    show("designated initializers", designated, 6);

    char vowels[] = {'a', 'e', 'i', 'o', 'u'};
    double voltages[3] = {229.8, 231.2, 230.0};
    printf("vowels[2] = %c, voltages[1] = %.1f\n", vowels[2], voltages[1]);
    return 0;
}
```

### Example 3: Days in each month and a frequency table  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

int main(void)
{
    const char *names[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                             "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    int total = 0;
    for (int m = 0; m < 12; m++)
        total += days[m];
    printf("Days in a year: %d. Month 7 is %s with %d days.\n", total, names[6], days[6]);

    /* Count how often each dice face appears */
    int rolls[] = {3, 6, 2, 3, 5, 6, 6, 1, 4, 3, 2, 6};
    int count[7] = {0};                     /* index 1..6 used */
    for (int i = 0; i < 12; i++)
        count[rolls[i]]++;                  /* the value is used as an index */
    for (int face = 1; face <= 6; face++)
        printf("Face %d: %d times\n", face, count[face]);
    return 0;
}
```

## Practice

1. Read 10 temperatures and print them in reverse order.
2. Store the squares of 0–19 in an array and print every fifth element.
3. Read n (≤ 100) and n numbers, then print the sum and average.
4. What happens if you write `a[10] = 5;` for `int a[10]`? Compile with `-fsanitize=address` and run.

---

[⬅ Day 038](../Day-038-Multi-File-Programs-and-Header-Files/README.md) · [🏠 Home](../README.md) · [Day 040 ➡](../Day-040-Array-Operations-Traverse-Max-Min-Reverse-Insert-and-Delete/README.md)
