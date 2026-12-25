# Day 084 · Command-Line Arguments: argc and argv

_Preprocessor and Advanced C_

## main with arguments
```c
int main(int argc, char *argv[])
```
- `argc` (argument count): number of words on the command line, **including the program name**.
- `argv` (argument vector): array of strings; `argv[0]` is the program name, `argv[1]` … `argv[argc-1]` the arguments, `argv[argc]` is NULL.

`./calc 12 + 5` → `argc = 4`, `argv = {"./calc", "12", "+", "5", NULL}`.

## Tips
- Arguments are **strings**: convert numbers with `strtol`/`strtod`.
- Check `argc` before using `argv[i]`, and print a **usage** message when arguments are wrong.
- Quotes keep spaces: `./prog "hello world"` is one argument.
- Options like `-v`, `-o file`: loop over argv and compare with `strcmp`. On Linux, `getopt()` (unistd.h) parses options for you.
- Running with arguments: in the terminal `./prog a b c`; in VS Code set `args` in launch.json; in Code::Blocks *Project → Set program's arguments*.

## Examples

### Example 1: Printing all arguments  ([`example_1.c`](example_1.c))

```c
// Run: ./example_1 voltage 230 "power factor" 0.9
#include <stdio.h>

int main(int argc, char *argv[])
{
    printf("argc = %d\n", argc);
    for (int i = 0; i < argc; i++)
        printf("argv[%d] = \"%s\"\n", i, argv[i]);
    printf("argv[argc] is %s\n", argv[argc] == NULL ? "NULL" : "not NULL");
    return 0;
}
```

### Example 2: A command-line calculator with usage and error checks  ([`example_2.c`](example_2.c))

```c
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
```

### Example 3: Options like -n, -u and file names (a mini word counter)  ([`example_3.c`](example_3.c))

```c
// Run: ./example_3 -l -w sample.txt
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main(int argc, char *argv[])
{
    int show_lines = 0, show_words = 0, files = 0;

    FILE *demo = fopen("sample.txt", "w");          /* create a file to count (for this demo) */
    if (demo) { fputs("C is fast.\nC is portable.\nC is everywhere.\n", demo); fclose(demo); }

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-l") == 0) { show_lines = 1; continue; }
        if (strcmp(argv[i], "-w") == 0) { show_words = 1; continue; }
        if (argv[i][0] == '-') { fprintf(stderr, "unknown option %s\n", argv[i]); return 1; }

        FILE *fp = fopen(argv[i], "r");
        if (!fp) { perror(argv[i]); continue; }
        files++;
        int c, lines = 0, words = 0, in_word = 0;
        while ((c = fgetc(fp)) != EOF) {
            if (c == '\n') lines++;
            if (isspace(c)) in_word = 0;
            else if (!in_word) { in_word = 1; words++; }
        }
        fclose(fp);
        if (show_lines) printf("%6d lines ", lines);
        if (show_words) printf("%6d words ", words);
        printf(" %s\n", argv[i]);
    }
    if (files == 0) fprintf(stderr, "usage: %s [-l] [-w] file...\n", argv[0]);
    remove("sample.txt");
    return 0;
}
```

## Practice

1. Write a program that prints the sum of all numbers given as arguments.
2. Write `./greet -n Name -t 3` that prints a greeting 3 times.
3. Write a `copy` program: `./copy source.txt dest.txt`.
4. Write a temperature converter: `./conv -c 37` prints Fahrenheit, `./conv -f 98.6` prints Celsius.

---

[⬅ Day 083](../Day-083-Conditional-Compilation-Include-Guards-and-Predefined-Macros/README.md) · [🏠 Home](../README.md) · [Day 085 ➡](../Day-085-Variadic-Functions-stdarg-h/README.md)
