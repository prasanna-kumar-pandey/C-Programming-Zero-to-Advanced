/* Day 069 · Arrays of Structures and Nested Structures
 * Sorting records with qsort and searching by name
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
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
