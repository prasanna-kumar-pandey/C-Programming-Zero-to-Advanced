/* Day 023 · The switch Statement
 * Day name, vowel check and month days
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
// Input: 3
// Input: e
// Input: 2
#include <stdio.h>

int main(void)
{
    int day;
    printf("Day number (1-7): ");
    scanf("%d", &day);
    switch (day) {
    case 1: printf("\nMonday\n"); break;
    case 2: printf("\nTuesday\n"); break;
    case 3: printf("\nWednesday\n"); break;
    case 4: printf("\nThursday\n"); break;
    case 5: printf("\nFriday\n"); break;
    case 6: case 7: printf("\nWeekend!\n"); break;
    default: printf("\nInvalid day\n");
    }

    char ch;
    printf("A letter: ");
    scanf(" %c", &ch);
    switch (ch) {
    case 'a': case 'e': case 'i': case 'o': case 'u':
    case 'A': case 'E': case 'I': case 'O': case 'U':
        printf("\n%c is a vowel\n", ch);
        break;
    default:
        printf("\n%c is not a vowel\n", ch);
    }

    int month;
    printf("Month number: ");
    scanf("%d", &month);
    switch (month) {
    case 2: printf("\n28 or 29 days\n"); break;
    case 4: case 6: case 9: case 11: printf("\n30 days\n"); break;
    default: printf("\n31 days\n");
    }
    return 0;
}
