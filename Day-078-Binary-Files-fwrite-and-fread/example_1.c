/* Day 078 · Binary Files: fwrite and fread
 * Saving and loading an array of structs in binary
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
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
