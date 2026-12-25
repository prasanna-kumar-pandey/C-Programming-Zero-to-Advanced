# Day 078 · Binary Files: fwrite and fread

_File Handling_

## Writing raw bytes
```c
fwrite(&record, sizeof record, 1, fp);          // write one struct
fwrite(array, sizeof array[0], n, fp);          // write n elements
size_t got = fread(&record, sizeof record, 1, fp);   // returns the number of ELEMENTS read
```
Open with `"wb"`, `"rb"`, `"ab"`, `"r+b"`.

## Binary vs. text files
| | Text | Binary |
|---|---|---|
| Content | human-readable characters | raw memory bytes |
| Size of the number 123456 | 6 characters | 4 bytes (int) |
| Speed | slower (formatting/parsing) | fast |
| Records | variable length | **fixed length** → random access possible |
| Portability | high | low: depends on sizes, padding and **endianness** |
| Open in an editor | yes | no (gibberish) |

## Caution
- Writing a struct that contains **pointers** saves the addresses, not the data they point to — useless after the program ends. Store arrays (`char name[30]`), not `char *`.
- A binary file written on one system may not be readable on another (different int size, endianness, padding). Real file formats define the exact bytes.

## Examples

### Example 1: Saving and loading an array of structs in binary  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

typedef struct {
    int id;
    char name[20];
    double balance;
} Account;

int main(void)
{
    Account accounts[3] = {{1, "Kiran", 15000.50}, {2, "Lalit", 820.00}, {3, "Mansi", 45210.75}};

    FILE *fp = fopen("accounts.dat", "wb");
    if (!fp) { perror("accounts.dat"); return 1; }
    size_t written = fwrite(accounts, sizeof accounts[0], 3, fp);
    fclose(fp);
    printf("wrote %zu records (%zu bytes each)\n", written, sizeof accounts[0]);

    Account loaded[10];
    fp = fopen("accounts.dat", "rb");
    if (!fp) { perror("accounts.dat"); return 1; }
    size_t n = fread(loaded, sizeof loaded[0], 10, fp);   /* asks for 10, gets 3 */
    fclose(fp);

    printf("read %zu records:\n", n);
    for (size_t i = 0; i < n; i++)
        printf("  %d %-6s %10.2f\n", loaded[i].id, loaded[i].name, loaded[i].balance);
    remove("accounts.dat");
    return 0;
}
```

### Example 2: Text vs. binary: file sizes  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

long file_size(const char *name)
{
    FILE *fp = fopen(name, "rb");
    if (!fp) return -1;
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fclose(fp);
    return size;
}

int main(void)
{
    FILE *t = fopen("numbers.txt", "w");
    FILE *b = fopen("numbers.bin", "wb");
    if (!t || !b) return 1;
    for (int i = 1000000; i < 1001000; i++) {
        fprintf(t, "%d\n", i);                 /* 8 characters per number */
        fwrite(&i, sizeof i, 1, b);            /* 4 bytes per number */
    }
    fclose(t);
    fclose(b);
    printf("1000 integers: text file %ld bytes, binary file %ld bytes\n",
           file_size("numbers.txt"), file_size("numbers.bin"));

    b = fopen("numbers.bin", "rb");
    int x, count = 0;
    long long sum = 0;
    while (b && fread(&x, sizeof x, 1, b) == 1) { sum += x; count++; }
    if (b) fclose(b);
    printf("read back %d numbers, sum = %lld\n", count, sum);
    remove("numbers.txt");
    remove("numbers.bin");
    return 0;
}
```

### Example 3: Appending records and reading them one by one  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>
#include <string.h>

typedef struct { int day; double kwh_generated; double kwh_used; } DailyEnergy;

void add_day(const char *file, int day, double gen, double used)
{
    FILE *fp = fopen(file, "ab");                 /* append in binary */
    if (!fp) return;
    DailyEnergy d = {day, gen, used};
    fwrite(&d, sizeof d, 1, fp);
    fclose(fp);
}

int main(void)
{
    const char *file = "solar.dat";
    remove(file);
    add_day(file, 1, 18.4, 14.2);
    add_day(file, 2, 21.0, 15.8);
    add_day(file, 3, 9.6, 16.1);
    add_day(file, 4, 19.9, 13.5);

    FILE *fp = fopen(file, "rb");
    if (!fp) return 1;
    DailyEnergy d;
    double net = 0;
    int days = 0;
    while (fread(&d, sizeof d, 1, fp) == 1) {
        days++;
        double surplus = d.kwh_generated - d.kwh_used;
        net += surplus;
        printf("day %d: generated %5.1f, used %5.1f, %s %.1f kWh\n", d.day, d.kwh_generated, d.kwh_used,
               surplus >= 0 ? "exported" : "imported", surplus >= 0 ? surplus : -surplus);
    }
    fclose(fp);
    printf("net export over %d days: %.1f kWh\n", days, net);
    remove(file);
    return 0;
}
```

## Practice

1. Save 5 `struct Book` records in a binary file and read them back.
2. Count the records in a binary file using its size and `sizeof(record)`.
3. Write an array of 100 doubles to a binary file and compute their average from the file.
4. Explain why storing a `char *name` member in a binary file does not work.

---

[⬅ Day 077](../Day-077-Formatted-File-I-O-fprintf-and-fscanf/README.md) · [🏠 Home](../README.md) · [Day 079 ➡](../Day-079-Random-Access-fseek-ftell-and-rewind/README.md)
