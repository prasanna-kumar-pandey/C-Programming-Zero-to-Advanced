/* Day 048 · Strings: Character Arrays and the Null Terminator
 * A string in memory, character by character
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

int main(void)
{
    char city[] = "Satna";

    printf("String: %s\n", city);
    printf("sizeof city = %zu (5 letters + the null character)\n", sizeof city);
    for (int i = 0; i < (int)sizeof city; i++)
        printf("city[%d] = '%c' (code %d)\n", i, city[i] ? city[i] : '0', city[i]);

    city[0] = 's';                  /* arrays can be modified */
    printf("Changed: %s\n", city);

    city[3] = '\0';                 /* cut the string early */
    printf("Cut at index 3: %s\n", city);
    return 0;
}
