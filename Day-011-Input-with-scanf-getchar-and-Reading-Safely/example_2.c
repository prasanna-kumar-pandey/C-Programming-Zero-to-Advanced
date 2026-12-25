/* Day 011 · Input with scanf, getchar and Reading Safely
 * The newline trap with %c and how to fix it
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
// Input: 21
// Input: Y
// Input: Asha
#include <stdio.h>

int main(void)
{
    int age;
    char answer;
    char name[30];

    printf("Age: ");
    scanf("%d", &age);

    printf("Are you a student (Y/N)? ");
    scanf(" %c", &answer);           /* the space skips the leftover '\n' */

    printf("First name: ");
    scanf("%29s", name);             /* no & for arrays; 29 = max chars, protects the array */

    printf("\n%s is %d years old, student: %c\n", name, age, answer);
    return 0;
}
