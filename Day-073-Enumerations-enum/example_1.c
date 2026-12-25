/* Day 073 · Enumerations: enum
 * Enum basics: values, switch and arrays
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

enum Day { MON, TUE, WED, THU, FRI, SAT, SUN, DAY_COUNT };
enum HttpLike { OK = 200, NOT_FOUND = 404, SERVER_ERROR = 500 };

const char *day_name[DAY_COUNT] = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};

int main(void)
{
    for (enum Day d = MON; d < DAY_COUNT; d++) {
        printf("%s = %d: ", day_name[d], d);
        switch (d) {
        case SAT:
        case SUN: printf("weekend\n"); break;
        default:  printf("working day\n");
        }
    }
    enum HttpLike codes[] = {OK, NOT_FOUND, SERVER_ERROR};
    for (int i = 0; i < 3; i++) printf("code %d\n", codes[i]);
    printf("sizeof(enum Day) = %zu\n", sizeof(enum Day));
    return 0;
}
