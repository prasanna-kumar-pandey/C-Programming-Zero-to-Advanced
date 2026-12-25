# Day 079 · Random Access: fseek, ftell and rewind

_File Handling_

## Moving the file position
Each open file has a **position** (offset in bytes) where the next read/write happens.
| Function | Does |
|----------|------|
| `fseek(fp, offset, origin)` | move; origin = `SEEK_SET` (start), `SEEK_CUR` (current), `SEEK_END` (end) |
| `ftell(fp)` | current position (long) |
| `rewind(fp)` | back to the start (and clear errors) |
| `fgetpos` / `fsetpos` | for very large files |

## Random access to fixed-size records
Record number k (0-based) starts at byte `k * sizeof(Record)`:
```c
fseek(fp, k * sizeof(Record), SEEK_SET);
fread(&r, sizeof r, 1, fp);             // read record k directly, no need to read 0..k-1
```
To **update** a record in place: open with `"r+b"`, seek, read, change, **seek back**, write.

## Rule for "+" modes
When switching between reading and writing on the same stream, call `fseek` (or `fflush` after writing) in between.

## File size
`fseek(fp, 0, SEEK_END); long size = ftell(fp);` (open in binary mode for an exact byte count).

## Examples

### Example 1: Reading any record directly  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

typedef struct { int roll; char name[16]; int marks; } Record;

int main(void)
{
    Record all[] = {{1, "Anil", 72}, {2, "Bina", 88}, {3, "Chandan", 64}, {4, "Diksha", 91}, {5, "Ekta", 79}};
    FILE *fp = fopen("records.dat", "wb");
    if (!fp) return 1;
    fwrite(all, sizeof all[0], 5, fp);
    fclose(fp);

    fp = fopen("records.dat", "rb");
    if (!fp) return 1;
    int wanted[] = {3, 0, 4};
    for (int i = 0; i < 3; i++) {
        Record r;
        fseek(fp, wanted[i] * (long)sizeof(Record), SEEK_SET);
        if (fread(&r, sizeof r, 1, fp) == 1)
            printf("record %d (at byte %ld): %d %s %d\n", wanted[i], wanted[i] * (long)sizeof(Record), r.roll, r.name, r.marks);
    }

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    printf("file size %ld bytes = %ld records\n", size, size / (long)sizeof(Record));

    fseek(fp, -(long)sizeof(Record), SEEK_END);       /* the last record */
    Record last;
    if (fread(&last, sizeof last, 1, fp) == 1) printf("last record: %s\n", last.name);
    fclose(fp);
    remove("records.dat");
    return 0;
}
```

### Example 2: Updating a record in place with r+b  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

typedef struct { int code; char item[16]; int stock; } Item;

int update_stock(const char *file, int index, int change)
{
    FILE *fp = fopen(file, "r+b");
    if (!fp) return 0;
    Item it;
    long pos = index * (long)sizeof(Item);
    fseek(fp, pos, SEEK_SET);
    if (fread(&it, sizeof it, 1, fp) != 1) { fclose(fp); return 0; }
    it.stock += change;
    fseek(fp, pos, SEEK_SET);                   /* go back before writing */
    fwrite(&it, sizeof it, 1, fp);
    fclose(fp);
    return 1;
}

int main(void)
{
    Item items[] = {{11, "Fuse 6A", 50}, {12, "Switch", 120}, {13, "Socket", 80}};
    FILE *fp = fopen("stock.dat", "wb");
    if (!fp) return 1;
    fwrite(items, sizeof items[0], 3, fp);
    fclose(fp);

    update_stock("stock.dat", 1, -35);          /* sold 35 switches */
    update_stock("stock.dat", 2, +20);          /* received 20 sockets */

    fp = fopen("stock.dat", "rb");
    if (!fp) return 1;
    Item it;
    while (fread(&it, sizeof it, 1, fp) == 1)
        printf("%d %-8s stock %d\n", it.code, it.item, it.stock);
    fclose(fp);
    remove("stock.dat");
    return 0;
}
```

### Example 3: ftell, rewind and reading a file backwards  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

int main(void)
{
    FILE *fp = fopen("word.txt", "w+");          /* write, then read the same file */
    if (!fp) return 1;
    fputs("EMBEDDED", fp);
    printf("position after writing: %ld\n", ftell(fp));

    rewind(fp);                                   /* back to the start */
    int first = fgetc(fp);                        /* read first, then ask the position */
    printf("first char: %c, position now %ld\n", first, ftell(fp));

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    printf("backwards: ");
    for (long i = size - 1; i >= 0; i--) {
        fseek(fp, i, SEEK_SET);
        putchar(fgetc(fp));
    }
    printf("\n");
    fclose(fp);
    remove("word.txt");
    return 0;
}
```

## Practice

1. Write a function that prints record number k of a binary file, or "not found" if k is too big.
2. Change the marks of a student in a binary file without rewriting the whole file.
3. Print the last 3 lines of a text file (hint: seek near the end and search backwards for '\n').
4. Swap the first and last records of a binary file.

---

[⬅ Day 078](../Day-078-Binary-Files-fwrite-and-fread/README.md) · [🏠 Home](../README.md) · [Day 080 ➡](../Day-080-File-Error-Handling-and-Command-Line-File-Tools/README.md)
