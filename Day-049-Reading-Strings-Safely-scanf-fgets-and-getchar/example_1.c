/* Day 049 · Reading Strings Safely: scanf, fgets and getchar
 * scanf with a width vs. fgets for a full line
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
// Input: Prasanna Kumar Pandey
// Input: NIT Kurukshetra, Haryana
#include <stdio.h>
#include <string.h>

int main(void)
{
    char first[20], rest[60];
    printf("Full name: ");
    scanf("%19s", first);                   /* reads only "Prasanna" */
    fgets(rest, sizeof rest, stdin);        /* the rest of the same line: " Kumar Pandey\n" */
    rest[strcspn(rest, "\n")] = '\0';
    printf("\nscanf read: [%s], the rest of the line was: [%s]\n", first, rest);

    char college[60];
    printf("College: ");
    if (fgets(college, sizeof college, stdin) != NULL) {
        college[strcspn(college, "\n")] = '\0';     /* remove the newline */
        printf("\nfgets read the whole line: [%s] (%zu characters)\n", college, strlen(college));
    }
    return 0;
}
