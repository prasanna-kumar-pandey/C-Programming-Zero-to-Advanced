/* Day 039 · Arrays: Declaration, Initialization and Indexing
 * Ways to initialize an array
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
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
