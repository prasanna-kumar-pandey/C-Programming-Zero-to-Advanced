# Day 075 · Files: fopen, fclose and File Modes

_File Handling_

## Why files?
Variables disappear when the program ends. Files keep data **permanently** on disk: student records, sensor logs, configuration, reports.

## The FILE pointer
```c
#include <stdio.h>
FILE *fp = fopen("data.txt", "w");    // open (create) for writing
if (fp == NULL) { perror("data.txt"); return 1; }
fprintf(fp, "Hello file\n");
fclose(fp);                           // flush and release
```

## Modes
| Mode | Meaning | If the file exists | If it doesn't |
|------|---------|--------------------|---------------|
| `"r"` | read | open | **fails** (NULL) |
| `"w"` | write | **erased** | created |
| `"a"` | append (write at the end) | open, keep content | created |
| `"r+"` | read and write | open | fails |
| `"w+"` | read and write | erased | created |
| `"a+"` | read and append | open | created |
| `"…b"` | binary mode: `"rb"`, `"wb"`, `"ab"`, `"r+b"` … | | |
| `"wx"` | (C11) create, fail if the file exists | fails | created |

## Text vs. binary
On Windows, text mode converts `\n` to `\r\n` when writing and back when reading; binary mode writes bytes unchanged. On Linux/macOS they are the same. Use **binary** for non-text data (structs, images).

## Always
1. Check `fopen`'s result. 2. `fclose` every file you open (unwritten data may be lost otherwise, and the number of open files is limited). 3. Use relative paths (the folder you run the program from) or full paths (`"C:\\data\\x.txt"` or `"C:/data/x.txt"` on Windows).

## Standard streams
`stdin` (keyboard), `stdout` (screen), `stderr` (screen, for errors) are `FILE *` too: `fprintf(stderr, "error\n");`.

## Examples

### Example 1: Write a file, then read it back  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

int main(void)
{
    FILE *fp = fopen("notes.txt", "w");
    if (fp == NULL) {
        perror("Cannot create notes.txt");
        return 1;
    }
    fprintf(fp, "C file handling notes\n");
    fprintf(fp, "1. Always check fopen\n");
    fprintf(fp, "2. Always call fclose\n");
    fclose(fp);
    printf("notes.txt written\n");

    fp = fopen("notes.txt", "r");
    if (fp == NULL) {
        perror("Cannot open notes.txt");
        return 1;
    }
    char line[100];
    int n = 0;
    while (fgets(line, sizeof line, fp) != NULL)
        printf("line %d: %s", ++n, line);
    fclose(fp);
    remove("notes.txt");          /* delete the file (cleanup for this example) */
    return 0;
}
```

### Example 2: Append mode: a growing log file  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <time.h>

void log_event(const char *message)
{
    FILE *fp = fopen("events.log", "a");     /* create if missing, keep old lines */
    if (!fp) { perror("events.log"); return; }
    time_t now = time(NULL);
    char stamp[32];
    strftime(stamp, sizeof stamp, "%Y-%m-%d %H:%M:%S", localtime(&now));
    fprintf(fp, "[%s] %s\n", stamp, message);
    fclose(fp);
}

int main(void)
{
    remove("events.log");                      /* start fresh for this demo */
    log_event("system started");
    log_event("breaker CB-3 tripped");
    log_event("breaker CB-3 reset");

    FILE *fp = fopen("events.log", "r");
    if (!fp) return 1;
    int c, lines = 0;
    while ((c = fgetc(fp)) != EOF)
        if (c == '\n') lines++;
    fclose(fp);
    printf("events.log has %d lines\n", lines);
    remove("events.log");
    return 0;
}
```

### Example 3: Errors when opening files, and writing to stderr  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <errno.h>
#include <string.h>

int main(void)
{
    FILE *fp = fopen("this_file_does_not_exist.txt", "r");
    if (fp == NULL) {
        fprintf(stderr, "fopen failed: %s (errno %d)\n", strerror(errno), errno);
        perror("perror says");                     /* same message, shorter to write */
    }

    fp = fopen("demo.txt", "w");
    if (!fp) return 1;
    fputs("data\n", fp);
    fclose(fp);

    fp = fopen("demo.txt", "wx");                  /* C11: fail if the file already exists */
    if (fp == NULL)
        printf("\"wx\" refused to overwrite demo.txt\n");
    else
        fclose(fp);
    remove("demo.txt");
    return 0;
}
```

## Practice

1. Write your name, roll number and branch to `me.txt`, then read and print it.
2. Append the current date and a message to `diary.txt` each time the program runs.
3. Open a file that does not exist with `"r"`, `"w"` and `"a"`. What happens in each case?
4. Write a program that prints errors to `stderr`. Run it with `./prog > out.txt` and see where each message goes.

---

[⬅ Day 074](../Day-074-Bit-Fields-Padding-and-Alignment/README.md) · [🏠 Home](../README.md) · [Day 076 ➡](../Day-076-Reading-and-Writing-Characters-and-Lines/README.md)
