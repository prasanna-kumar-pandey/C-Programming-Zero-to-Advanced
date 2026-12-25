# Day 076 · Reading and Writing Characters and Lines

_File Handling_

## Character I/O
| Function | Does |
|----------|------|
| `fgetc(fp)` / `getc(fp)` | read one char; returns `int` (EOF at the end) |
| `fputc(c, fp)` / `putc` | write one char |
| `ungetc(c, fp)` | push a char back |

## Line I/O
| Function | Does |
|----------|------|
| `fgets(buf, size, fp)` | read a line (keeps `'\n'`), NULL at end |
| `fputs(s, fp)` | write a string (no newline added) |

## The correct reading loop
```c
int c;                          // int, not char: EOF must fit
while ((c = fgetc(fp)) != EOF) { ... }
while (fgets(line, sizeof line, fp)) { ... }
```
**Don't** write `while (!feof(fp))`: `feof` becomes true only **after** a read has failed, so the last line is processed twice. Test the return value of the read function instead.

## Typical tasks
Copy a file, count characters/words/lines (like `wc`), convert case, search for a word (like `grep`), number the lines, merge two files.

## Examples

### Example 1: Copy a file character by character and count it  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <ctype.h>

int main(void)
{
    FILE *out = fopen("source.txt", "w");
    if (!out) return 1;
    fputs("Kirchhoff's current law: the sum of currents\n", out);
    fputs("entering a node equals the sum leaving it.\n", out);
    fputs("KVL: the sum of voltages around a loop is zero.\n", out);
    fclose(out);

    FILE *src = fopen("source.txt", "r");
    FILE *dst = fopen("copy_upper.txt", "w");
    if (!src || !dst) { perror("open"); return 1; }

    int c, chars = 0, words = 0, lines = 0, in_word = 0;
    while ((c = fgetc(src)) != EOF) {
        fputc(toupper(c), dst);           /* copy, converted to upper case */
        chars++;
        if (c == '\n') lines++;
        if (isspace(c)) in_word = 0;
        else if (!in_word) { in_word = 1; words++; }
    }
    fclose(src);
    fclose(dst);
    printf("%d lines, %d words, %d characters\n", lines, words, chars);

    FILE *check = fopen("copy_upper.txt", "r");
    char line[100];
    if (check && fgets(line, sizeof line, check)) printf("first line of the copy: %s", line);
    if (check) fclose(check);
    remove("source.txt");
    remove("copy_upper.txt");
    return 0;
}
```

### Example 2: A mini grep: print numbered lines containing a word  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <string.h>

int main(void)
{
    FILE *fp = fopen("log.txt", "w");
    if (!fp) return 1;
    fputs("08:00 feeder F1 normal\n09:15 feeder F2 OVERLOAD warning\n10:30 feeder F1 normal\n"
          "11:45 feeder F3 OVERLOAD trip\n12:00 maintenance done\n", fp);
    fclose(fp);

    const char *word = "OVERLOAD";
    fp = fopen("log.txt", "r");
    if (!fp) return 1;
    char line[200];
    int number = 0, matches = 0;
    while (fgets(line, sizeof line, fp)) {
        number++;
        if (strstr(line, word)) {
            printf("%3d: %s", number, line);
            matches++;
        }
    }
    fclose(fp);
    printf("%d of %d lines contain \"%s\"\n", matches, number, word);
    remove("log.txt");
    return 0;
}
```

### Example 3: Why while(!feof(fp)) is wrong  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

int main(void)
{
    FILE *fp = fopen("three.txt", "w");
    if (!fp) return 1;
    fputs("one\ntwo\nthree\n", fp);
    fclose(fp);

    char line[50] = "";
    fp = fopen("three.txt", "r");
    if (!fp) return 1;
    printf("Wrong loop:\n");
    while (!feof(fp)) {                       /* feof is only true AFTER a failed read */
        fgets(line, sizeof line, fp);         /* last time it fails, line keeps "three" */
        printf("  got: %s", line);
    }
    fclose(fp);

    fp = fopen("three.txt", "r");
    if (!fp) return 1;
    printf("Right loop:\n");
    while (fgets(line, sizeof line, fp) != NULL)
        printf("  got: %s", line);
    fclose(fp);
    remove("three.txt");
    return 0;
}
```

## Practice

1. Write a program that copies a file line by line and adds line numbers.
2. Count how many times each vowel appears in a file.
3. Merge two text files into a third, alternating their lines.
4. Find the longest line in a file and print its number and length.

---

[⬅ Day 075](../Day-075-Files-fopen-fclose-and-File-Modes/README.md) · [🏠 Home](../README.md) · [Day 077 ➡](../Day-077-Formatted-File-I-O-fprintf-and-fscanf/README.md)
