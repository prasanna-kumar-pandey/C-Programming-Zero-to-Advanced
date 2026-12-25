# Day 041 · Arrays and Functions

_Arrays_

## Passing an array to a function
```c
double average(const int a[], int n);   // a[] here means "pointer to int"
...
average(marks, 60);                      // pass the name (address of the first element) and the size
```
- The function receives the **address**, not a copy: **changes to elements affect the caller's array**.
- The function **cannot know the size**: `sizeof a` inside the function gives the size of a pointer (8), not of the array. Always pass the length.
- Mark the parameter `const` when the function only reads the array: the compiler then stops accidental changes.
- `int a[]`, `int a[10]` and `int *a` are the same thing as parameters.

## Returning an array
A function cannot return an array. Options:
1. the **caller provides** the result array as a parameter (most common),
2. return a pointer to **dynamically allocated** memory (the caller must `free` it),
3. wrap the array in a `struct` and return the struct.
Never return a pointer to a **local** array.

## Examples

### Example 1: Functions that read an array (const) and change an array  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

double average(const int a[], int n)
{
    long sum = 0;
    for (int i = 0; i < n; i++)
        sum += a[i];
    return n > 0 ? (double)sum / n : 0;
}

int index_of_max(const int a[], int n)
{
    int best = 0;
    for (int i = 1; i < n; i++)
        if (a[i] > a[best]) best = i;
    return best;
}

void add_grace(int a[], int n, int grace)     /* changes the caller's array */
{
    for (int i = 0; i < n; i++)
        if (a[i] >= 35 && a[i] < 40)
            a[i] += grace;
}

void print(const char *label, const int a[], int n)
{
    printf("%s:", label);
    for (int i = 0; i < n; i++) printf(" %d", a[i]);
    printf("\n");
}

int main(void)
{
    int marks[] = {56, 38, 91, 37, 74, 22, 39};
    int n = sizeof marks / sizeof marks[0];

    print("marks", marks, n);
    printf("average = %.2f, topper index = %d\n", average(marks, n), index_of_max(marks, n));
    add_grace(marks, n, 3);
    print("after grace", marks, n);
    return 0;
}
```

### Example 2: sizeof inside a function is NOT the array size  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

void wrong_size(int a[])
{
    /* a is really a pointer here: sizeof gives the pointer size */
    printf("inside the function sizeof a = %zu (size of a pointer)\n", sizeof(int *));
    (void)a;
}

int main(void)
{
    int data[50];
    printf("in main sizeof data = %zu, elements = %zu\n", sizeof data, sizeof data / sizeof data[0]);
    wrong_size(data);
    printf("So always pass the number of elements as a separate parameter.\n");
    return 0;
}
```

### Example 3: The caller provides the output array  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

/* Writes the moving average of window k into out[]; returns how many values were written */
int moving_average(const double in[], int n, int k, double out[])
{
    int count = 0;
    for (int i = 0; i + k <= n; i++) {
        double sum = 0;
        for (int j = i; j < i + k; j++)
            sum += in[j];
        out[count++] = sum / k;
    }
    return count;
}

/* Copies only the values above a threshold; returns the new count */
int filter_above(const double in[], int n, double limit, double out[])
{
    int m = 0;
    for (int i = 0; i < n; i++)
        if (in[i] > limit)
            out[m++] = in[i];
    return m;
}

int main(void)
{
    double current[] = {4.1, 4.4, 5.0, 7.9, 5.2, 4.8, 4.6, 9.3};
    double smooth[8], spikes[8];

    int m = moving_average(current, 8, 3, smooth);
    printf("3-point moving average:");
    for (int i = 0; i < m; i++) printf(" %.2f", smooth[i]);

    int s = filter_above(current, 8, 7.0, spikes);
    printf("\nSpikes above 7 A (%d):", s);
    for (int i = 0; i < s; i++) printf(" %.1f", spikes[i]);
    printf("\n");
    return 0;
}
```

## Practice

1. Write `void reverse(int a[], int n)` and `int count(const int a[], int n, int x)`.
2. Write `int is_sorted(const int a[], int n)`.
3. Write `void merge_sorted(const int a[], int na, const int b[], int nb, int out[])`.
4. Write `void normalize(double a[], int n)` that scales the values so that the largest becomes 1.0.

---

[⬅ Day 040](../Day-040-Array-Operations-Traverse-Max-Min-Reverse-Insert-and-Delete/README.md) · [🏠 Home](../README.md) · [Day 042 ➡](../Day-042-Two-Dimensional-Arrays-and-Matrices/README.md)
