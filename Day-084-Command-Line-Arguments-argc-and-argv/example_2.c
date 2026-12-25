/* Day 084 · Command-Line Arguments: argc and argv
 * A command-line calculator with usage and error checks
 * Compile: gcc example_2.c -o example_2 -lm
 */
// Run: ./example_2 12.5 x 4
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int to_number(const char *s, double *out)
{
    char *end;
    *out = strtod(s, &end);
    return end != s && *end == '\0';
}

int main(int argc, char *argv[])
{
    if (argc != 4) {
        fprintf(stderr, "usage: %s <number> <+|-|x|/> <number>\n", argv[0]);
        return 1;
    }
    double a, b;
    if (!to_number(argv[1], &a) || !to_number(argv[3], &b)) {
        fprintf(stderr, "error: '%s' and '%s' must be numbers\n", argv[1], argv[3]);
        return 1;
    }
    char op = argv[2][0];
    double r;
    switch (op) {
    case '+': r = a + b; break;
    case '-': r = a - b; break;
    case 'x': case '*': r = a * b; break;          /* '*' would be expanded by the shell: use x */
    case '/':
        if (b == 0) { fprintf(stderr, "error: division by zero\n"); return 1; }
        r = a / b; break;
    default:
        fprintf(stderr, "error: unknown operator '%s'\n", argv[2]);
        return 1;
    }
    printf("%g %c %g = %g\n", a, op, b, r);
    return 0;
}
