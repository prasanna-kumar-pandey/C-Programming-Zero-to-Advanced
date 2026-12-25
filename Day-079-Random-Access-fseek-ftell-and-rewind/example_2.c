/* Day 079 · Random Access: fseek, ftell and rewind
 * Updating a record in place with r+b
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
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
