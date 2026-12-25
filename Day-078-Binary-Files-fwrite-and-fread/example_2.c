/* Day 078 · Binary Files: fwrite and fread
 * Text vs. binary: file sizes
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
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
