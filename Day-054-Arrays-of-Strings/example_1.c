/* Day 054 · Arrays of Strings
 * Reading names into a 2D char array and searching
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
// Input: Kavya
// Input: Tarun
// Input: Prasanna
// Input: Neha
#include <stdio.h>
#include <string.h>

#define MAX 4
#define LEN 20

int main(void)
{
    char names[MAX][LEN];
    for (int i = 0; i < MAX; i++) {
        printf("Name %d: ", i + 1);
        if (fgets(names[i], LEN, stdin) == NULL) return 1;
        names[i][strcspn(names[i], "\n")] = '\0';
    }

    printf("\n\nYou entered:\n");
    for (int i = 0; i < MAX; i++)
        printf("%d. %-10s (%zu letters)\n", i + 1, names[i], strlen(names[i]));

    const char *key = "Prasanna";
    for (int i = 0; i < MAX; i++)
        if (strcmp(names[i], key) == 0)
            printf("%s found at position %d\n", key, i + 1);
    return 0;
}
