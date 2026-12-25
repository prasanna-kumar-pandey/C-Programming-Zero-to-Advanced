/* Day 054 · Arrays of Strings
 * Sorting names: copying text vs. swapping pointers
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>
#include <string.h>

int main(void)
{
    char fixed[5][12] = {"Varun", "Ishita", "Kabir", "Ananya", "Rohan"};
    for (int i = 0; i < 4; i++)                       /* bubble sort, copying text */
        for (int j = 0; j < 4 - i; j++)
            if (strcmp(fixed[j], fixed[j + 1]) > 0) {
                char t[12];
                strcpy(t, fixed[j]);
                strcpy(fixed[j], fixed[j + 1]);
                strcpy(fixed[j + 1], t);
            }
    printf("2D array sorted :");
    for (int i = 0; i < 5; i++) printf(" %s", fixed[i]);

    const char *ptrs[] = {"Varun", "Ishita", "Kabir", "Ananya", "Rohan"};
    for (int i = 0; i < 4; i++)                       /* swap pointers only */
        for (int j = 0; j < 4 - i; j++)
            if (strcmp(ptrs[j], ptrs[j + 1]) > 0) {
                const char *t = ptrs[j];
                ptrs[j] = ptrs[j + 1];
                ptrs[j + 1] = t;
            }
    printf("\npointers sorted :");
    for (int i = 0; i < 5; i++) printf(" %s", ptrs[i]);
    printf("\nmemory: 2D array %zu bytes, pointer array %zu bytes + the strings\n", sizeof fixed, sizeof ptrs);
    return 0;
}
