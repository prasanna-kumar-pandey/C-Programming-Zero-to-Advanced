/* Day 055 · Converting Between Strings and Numbers: sprintf, sscanf, atoi and strtol
 * atoi vs. strtol: detecting bad input
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

int parse_int(const char *text, long *out)
{
    char *end;
    errno = 0;
    long v = strtol(text, &end, 10);
    if (end == text) return 0;                  /* no number */
    if (*end != '\0') return 0;                 /* junk after the number */
    if (errno == ERANGE) return 0;              /* out of range */
    *out = v;
    return 1;
}

int main(void)
{
    const char *inputs[] = {"230", "-15", "12abc", "abc", "", "99999999999999999999"};
    for (int i = 0; i < 6; i++) {
        long v;
        printf("%-22s atoi = %-11d ", inputs[i], atoi(inputs[i]));
        if (parse_int(inputs[i], &v)) printf("strtol: valid %ld\n", v);
        else                          printf("strtol: INVALID\n");
    }

    printf("strtol(\"ff\", 16) = %ld, strtol(\"1011\", 2) = %ld, strtol(\"777\", 8) = %ld\n",
           strtol("ff", NULL, 16), strtol("1011", NULL, 2), strtol("777", NULL, 8));
    printf("strtod(\"3.3e3 V\") = %.1f\n", strtod("3.3e3 V", NULL));
    return 0;
}
