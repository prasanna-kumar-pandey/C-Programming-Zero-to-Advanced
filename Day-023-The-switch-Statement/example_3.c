/* Day 023 · The switch Statement
 * Fall-through: what happens without break
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

int main(void)
{
    int level = 2;
    printf("Permissions for level %d:\n", level);
    switch (level) {          /* intentional fall-through: higher levels get everything below */
    case 3:
        printf("  - delete records\n");
        /* fall through */
    case 2:
        printf("  - edit records\n");
        /* fall through */
    case 1:
        printf("  - view records\n");
        break;
    default:
        printf("  - none\n");
    }
    return 0;
}
