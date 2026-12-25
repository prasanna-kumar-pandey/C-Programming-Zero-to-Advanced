/* Day 045 · Sorting I: Bubble Sort, Selection Sort and Insertion Sort
 * Sorting in descending order and sorting names with marks together
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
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
