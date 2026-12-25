# Day 077 · Formatted File I/O: fprintf and fscanf

_File Handling_

## fprintf and fscanf
They work exactly like printf/scanf but take a `FILE *` first:
```c
fprintf(fp, "%d %s %.2f\n", roll, name, cgpa);       // write a record per line
while (fscanf(fp, "%d %29s %lf", &roll, name, &cgpa) == 3) { ... }   // read until it fails
```
- `fscanf` returns the number of items read, or `EOF`. Loop **while it returns the expected count**.
- `%s` stops at spaces: names with spaces need another format (e.g. separate fields with commas and read lines with fgets + sscanf, or use `%[^,]`).

## Robust approach for real files
Read each **line** with `fgets`, then parse it with `sscanf` (or `strtok`/`strtol`). A bad line can be reported and skipped without breaking the rest of the file.

## A simple record file
Text formats (one record per line, fields separated by spaces, commas or tabs) are easy to read by humans, open in Excel (CSV) and exchange with Python/MATLAB.

## Examples

### Example 1: Saving and loading student records as text  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

struct Student { int roll; char name[30]; double cgpa; };

int main(void)
{
    struct Student out[] = {{1, "Aarav", 8.4}, {2, "Bhavya", 9.2}, {3, "Charvi", 7.6}, {4, "Dhruv", 8.9}};

    FILE *fp = fopen("students.txt", "w");
    if (!fp) { perror("students.txt"); return 1; }
    for (int i = 0; i < 4; i++)
        fprintf(fp, "%d %s %.2f\n", out[i].roll, out[i].name, out[i].cgpa);
    fclose(fp);

    struct Student in[10];
    int n = 0;
    fp = fopen("students.txt", "r");
    if (!fp) { perror("students.txt"); return 1; }
    while (n < 10 && fscanf(fp, "%d %29s %lf", &in[n].roll, in[n].name, &in[n].cgpa) == 3)
        n++;
    fclose(fp);

    double sum = 0;
    for (int i = 0; i < n; i++) {
        printf("%d %-8s %.2f\n", in[i].roll, in[i].name, in[i].cgpa);
        sum += in[i].cgpa;
    }
    printf("%d records loaded, average CGPA %.2f\n", n, sum / n);
    remove("students.txt");
    return 0;
}
```

### Example 2: Robust reading: fgets + sscanf and skipping bad lines  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int main(void)
{
    FILE *fp = fopen("meters.txt", "w");
    if (!fp) return 1;
    fputs("# meter units rate\n", fp);
    fputs("M101 245 6.5\n", fp);
    fputs("M102 abc 6.5\n", fp);       /* bad line */
    fputs("M103 180 6.5\n", fp);
    fputs("\n", fp);                   /* empty line */
    fputs("M104 410 7.0\n", fp);
    fclose(fp);

    fp = fopen("meters.txt", "r");
    if (!fp) return 1;
    char line[100], id[10];
    int units, line_no = 0;
    double rate, total = 0;
    while (fgets(line, sizeof line, fp)) {
        line_no++;
        if (line[0] == '#' || line[0] == '\n') continue;     /* comment or empty */
        if (sscanf(line, "%9s %d %lf", id, &units, &rate) != 3) {
            fprintf(stderr, "line %d skipped: bad format\n", line_no);
            continue;
        }
        printf("%s: %d units x Rs %.2f = Rs %.2f\n", id, units, rate, units * rate);
        total += units * rate;
    }
    fclose(fp);
    printf("total billed: Rs %.2f\n", total);
    remove("meters.txt");
    return 0;
}
```

### Example 3: Generating a report file from data  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <math.h>

int main(void)
{
    FILE *fp = fopen("sine_table.txt", "w");
    if (!fp) { perror("sine_table.txt"); return 1; }

    const double PI = acos(-1.0);
    fprintf(fp, "%6s %10s %10s\n", "deg", "sin", "cos");
    for (int deg = 0; deg <= 90; deg += 15)
        fprintf(fp, "%6d %10.6f %10.6f\n", deg, sin(deg * PI / 180), cos(deg * PI / 180));
    fclose(fp);

    fp = fopen("sine_table.txt", "r");
    if (!fp) return 1;
    char line[80];
    while (fgets(line, sizeof line, fp)) fputs(line, stdout);
    fclose(fp);
    remove("sine_table.txt");
    return 0;
}
```

## Practice

1. Read a file of numbers (one per line) and write their squares to another file.
2. Store employees (id, name, salary) in a text file and print those earning above the average.
3. Read a file with names that contain spaces, separated by commas, using `%[^,]`.
4. Write a multiplication table for 1–10 into a file.

---

[⬅ Day 076](../Day-076-Reading-and-Writing-Characters-and-Lines/README.md) · [🏠 Home](../README.md) · [Day 078 ➡](../Day-078-Binary-Files-fwrite-and-fread/README.md)
