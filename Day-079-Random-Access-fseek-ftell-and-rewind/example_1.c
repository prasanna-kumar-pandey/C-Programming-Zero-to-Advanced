/* Day 079 · Random Access: fseek, ftell and rewind
 * Reading any record directly
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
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
