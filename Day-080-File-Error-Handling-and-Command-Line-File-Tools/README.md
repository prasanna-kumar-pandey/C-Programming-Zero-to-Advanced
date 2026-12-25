# Day 080 · File Error Handling and Command-Line File Tools

_File Handling_

## Detecting errors
| Function | Use |
|----------|-----|
| return values | `fopen` → NULL, `fgets` → NULL, `fscanf` → count/EOF, `fread`/`fwrite` → elements done, `fclose` → EOF on error |
| `errno` (`<errno.h>`) | error code set by the library |
| `perror("msg")` | prints "msg: description of errno" to stderr |
| `strerror(errno)` | the description as a string |
| `ferror(fp)` | did a read/write error happen? |
| `feof(fp)` | did a read reach the end? (check **after** a read fails, to know why) |
| `clearerr(fp)` | reset the error/EOF flags |

## Exit codes
Return `0` / `EXIT_SUCCESS` for success and a non-zero value (`EXIT_FAILURE`) for errors. Scripts and other programs check it (`echo $?` on Linux, `echo %ERRORLEVEL%` on Windows).

## Redirection and pipes
Programs that read `stdin` and write `stdout` can work with files without opening them:
```
./wordcount < input.txt > result.txt     # input from a file, output to a file
./generate | ./wordcount                 # output of one program into another
./prog 2> errors.txt                     # only stderr to a file
```

## Other useful functions
`remove(name)` deletes a file, `rename(old, new)` renames, `tmpfile()` creates a temporary file deleted on close, `fflush(fp)` forces buffered data out, `setvbuf` controls buffering.

## Examples

### Example 1: Checking every step and returning proper exit codes  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

int copy_file(const char *from, const char *to)
{
    FILE *in = fopen(from, "rb");
    if (!in) {
        fprintf(stderr, "cannot open '%s': %s\n", from, strerror(errno));
        return 0;
    }
    FILE *out = fopen(to, "wb");
    if (!out) {
        perror(to);
        fclose(in);
        return 0;
    }
    char buf[4096];
    size_t n;
    while ((n = fread(buf, 1, sizeof buf, in)) > 0)
        if (fwrite(buf, 1, n, out) != n) { perror("write"); break; }
    int ok = !ferror(in) && !ferror(out);
    fclose(in);
    if (fclose(out) == EOF) ok = 0;        /* closing can fail too (disk full) */
    return ok;
}

int main(void)
{
    FILE *fp = fopen("original.txt", "w");
    if (!fp) return EXIT_FAILURE;
    fputs("important data\n", fp);
    fclose(fp);

    printf("copy existing file: %s\n", copy_file("original.txt", "backup.txt") ? "OK" : "FAILED");
    printf("copy missing file : %s\n", copy_file("missing.txt", "x.txt") ? "OK" : "FAILED");
    remove("original.txt");
    remove("backup.txt");
    return EXIT_SUCCESS;
}
```

### Example 2: A filter program: reads stdin, writes stdout (use with < and >)  ([`example_2.c`](example_2.c))

```c
// Input: temperature,25.5
// Input: humidity,61
// Input: voltage,230.2
// Usage: ./example_2 < sensors.csv > report.txt
#include <stdio.h>
#include <string.h>

int main(void)
{
    char line[128];
    int n = 0;
    while (fgets(line, sizeof line, stdin)) {
        line[strcspn(line, "\r\n")] = '\0';
        char *comma = strchr(line, ',');
        if (!comma) {
            fprintf(stderr, "skipping line without a comma: %s\n", line);
            continue;
        }
        *comma = '\0';
        printf("%-12s : %s\n", line, comma + 1);
        n++;
    }
    fprintf(stderr, "%d records processed\n", n);    /* status messages go to stderr */
    return 0;
}
```

### Example 3: feof vs. ferror and temporary files  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

int main(void)
{
    FILE *tmp = tmpfile();                    /* deleted automatically when closed */
    if (!tmp) { perror("tmpfile"); return 1; }
    for (int i = 1; i <= 5; i++) fprintf(tmp, "%d\n", i * i);
    rewind(tmp);

    int x, sum = 0;
    while (fscanf(tmp, "%d", &x) == 1) sum += x;

    if (feof(tmp))       printf("stopped because the end of the file was reached; sum = %d\n", sum);
    else if (ferror(tmp)) printf("stopped because of a read error\n");
    else                 printf("stopped because of bad data\n");
    fclose(tmp);

    if (rename("no_such_file.txt", "new.txt") != 0)
        perror("rename");
    return 0;
}
```

## Practice

1. Write `cat`-like program: print every file given as a command-line argument, reporting missing files on stderr.
2. Make the copy program print how many bytes were copied.
3. Write a filter that converts its input to upper case, and use it with `<` and `>`.
4. Make a program return exit code 2 if a file is missing and 3 if its content is invalid.

---

[⬅ Day 079](../Day-079-Random-Access-fseek-ftell-and-rewind/README.md) · [🏠 Home](../README.md) · [Day 081 ➡](../Day-081-Practice-Day-Processing-a-CSV-Data-File/README.md)
