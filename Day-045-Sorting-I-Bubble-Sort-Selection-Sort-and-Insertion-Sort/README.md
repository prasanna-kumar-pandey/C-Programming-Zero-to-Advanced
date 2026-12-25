# Day 045 · Sorting I: Bubble Sort, Selection Sort and Insertion Sort

_Arrays_

## Why sorting matters
Sorted data allows binary search, finding duplicates, medians and ranks easily. These three simple algorithms are asked in every exam and interview.

| Algorithm | Idea | Best | Worst | Stable | Swaps |
|-----------|------|------|-------|--------|-------|
| **Bubble** | swap neighbours that are out of order; the largest "bubbles" to the end in each pass | O(n) with early exit | O(n²) | yes | many |
| **Selection** | find the minimum of the unsorted part and put it at the front | O(n²) | O(n²) | no | at most n−1 |
| **Insertion** | take the next element and insert it into the sorted left part | O(n) (nearly sorted data) | O(n²) | yes | – |

**Stable** = equal elements keep their original order (important when sorting records by one field).

Insertion sort is the best of the three in practice and is used inside faster algorithms for small parts.

## Examples

### Example 1: Bubble sort with early exit and passes shown  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

void print(const int a[], int n)
{
    for (int i = 0; i < n; i++) printf("%3d", a[i]);
    printf("\n");
}

void bubble_sort(int a[], int n)
{
    for (int pass = 0; pass < n - 1; pass++) {
        int swapped = 0;
        for (int j = 0; j < n - 1 - pass; j++) {     /* the last 'pass' elements are already in place */
            if (a[j] > a[j + 1]) {
                int t = a[j]; a[j] = a[j + 1]; a[j + 1] = t;
                swapped = 1;
            }
        }
        printf("after pass %d:", pass + 1);
        print(a, n);
        if (!swapped) break;                          /* already sorted: stop early */
    }
}

int main(void)
{
    int a[] = {29, 10, 14, 37, 13, 5};
    int n = sizeof a / sizeof a[0];
    printf("original    :"); print(a, n);
    bubble_sort(a, n);
    return 0;
}
```

### Example 2: Selection sort and insertion sort  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

void print(const char *label, const int a[], int n)
{
    printf("%-10s:", label);
    for (int i = 0; i < n; i++) printf("%4d", a[i]);
    printf("\n");
}

void selection_sort(int a[], int n)
{
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++)
            if (a[j] < a[min]) min = j;
        if (min != i) { int t = a[i]; a[i] = a[min]; a[min] = t; }
    }
}

void insertion_sort(int a[], int n)
{
    for (int i = 1; i < n; i++) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key) {      /* shift bigger elements right */
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;                     /* drop the key into the gap */
    }
}

int main(void)
{
    int a[] = {64, 25, 12, 22, 11, 90, 3};
    int b[] = {64, 25, 12, 22, 11, 90, 3};
    int n = 7;
    print("input", a, n);
    selection_sort(a, n);
    print("selection", a, n);
    insertion_sort(b, n);
    print("insertion", b, n);
    return 0;
}
```

### Example 3: Sorting in descending order and sorting names with marks together  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <string.h>

int main(void)
{
    char names[5][12] = {"Kabir", "Anaya", "Rohit", "Meera", "Tanvi"};
    int marks[5] = {78, 92, 65, 92, 81};

    /* insertion sort by marks (descending); stable, so Anaya stays before Meera */
    for (int i = 1; i < 5; i++) {
        int key = marks[i];
        char key_name[12];
        strcpy(key_name, names[i]);
        int j = i - 1;
        while (j >= 0 && marks[j] < key) {
            marks[j + 1] = marks[j];
            strcpy(names[j + 1], names[j]);
            j--;
        }
        marks[j + 1] = key;
        strcpy(names[j + 1], key_name);
    }
    printf("Rank list:\n");
    for (int i = 0; i < 5; i++)
        printf("%d. %-6s %d\n", i + 1, names[i], marks[i]);
    return 0;
}
```

## Practice

1. Count the number of swaps and comparisons made by each of the three algorithms on the same array.
2. Sort an array of doubles in descending order with selection sort.
3. Sort only the even positions of an array.
4. Show with an example that selection sort is not stable.

---

[⬅ Day 044](../Day-044-Searching-Linear-Search-and-Binary-Search/README.md) · [🏠 Home](../README.md) · [Day 046 ➡](../Day-046-Sorting-II-Merge-Sort-Quick-Sort-Counting-Sort-and-qsort/README.md)
