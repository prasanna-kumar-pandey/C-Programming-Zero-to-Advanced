# Day 054 · Arrays of Strings

_Strings_

## Two ways to store many strings
**1. A 2D char array** — every string gets the same fixed space:
```c
char names[4][20] = {"Asha", "Bharat", "Chetan", "Diya"};   // 4 strings, each up to 19 chars
strcpy(names[1], "Bhavya");                                 // can be modified
```
**2. An array of pointers** — each pointer points to a string literal (or to malloc'ed memory):
```c
const char *days[] = {"Mon", "Tue", "Wed"};   // no wasted space, but the literals are read-only
```

| | `char names[N][LEN]` | `const char *names[N]` |
|---|---|---|
| Memory | N × LEN bytes (may waste space) | N pointers + exact strings |
| Modify the text | yes | no (literals); yes if pointing to malloc'ed memory |
| Swap two names | copy characters (strcpy ×3) | swap two pointers (fast) |

## Sorting strings
Compare with `strcmp`. With a pointer array, sort by **swapping pointers** — much cheaper than copying text.

## Examples

### Example 1: Reading names into a 2D char array and searching  ([`example_1.c`](example_1.c))

```c
// Input: Kavya
// Input: Tarun
// Input: Prasanna
// Input: Neha
#include <stdio.h>
#include <string.h>

#define MAX 4
#define LEN 20

int main(void)
{
    char names[MAX][LEN];
    for (int i = 0; i < MAX; i++) {
        printf("Name %d: ", i + 1);
        if (fgets(names[i], LEN, stdin) == NULL) return 1;
        names[i][strcspn(names[i], "\n")] = '\0';
    }

    printf("\n\nYou entered:\n");
    for (int i = 0; i < MAX; i++)
        printf("%d. %-10s (%zu letters)\n", i + 1, names[i], strlen(names[i]));

    const char *key = "Prasanna";
    for (int i = 0; i < MAX; i++)
        if (strcmp(names[i], key) == 0)
            printf("%s found at position %d\n", key, i + 1);
    return 0;
}
```

### Example 2: Sorting names: copying text vs. swapping pointers  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <string.h>

int main(void)
{
    char fixed[5][12] = {"Varun", "Ishita", "Kabir", "Ananya", "Rohan"};
    for (int i = 0; i < 4; i++)                       /* bubble sort, copying text */
        for (int j = 0; j < 4 - i; j++)
            if (strcmp(fixed[j], fixed[j + 1]) > 0) {
                char t[12];
                strcpy(t, fixed[j]);
                strcpy(fixed[j], fixed[j + 1]);
                strcpy(fixed[j + 1], t);
            }
    printf("2D array sorted :");
    for (int i = 0; i < 5; i++) printf(" %s", fixed[i]);

    const char *ptrs[] = {"Varun", "Ishita", "Kabir", "Ananya", "Rohan"};
    for (int i = 0; i < 4; i++)                       /* swap pointers only */
        for (int j = 0; j < 4 - i; j++)
            if (strcmp(ptrs[j], ptrs[j + 1]) > 0) {
                const char *t = ptrs[j];
                ptrs[j] = ptrs[j + 1];
                ptrs[j + 1] = t;
            }
    printf("\npointers sorted :");
    for (int i = 0; i < 5; i++) printf(" %s", ptrs[i]);
    printf("\nmemory: 2D array %zu bytes, pointer array %zu bytes + the strings\n", sizeof fixed, sizeof ptrs);
    return 0;
}
```

### Example 3: A word lookup table: month names, number to words  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

const char *ones[] = {"", "one", "two", "three", "four", "five", "six", "seven", "eight", "nine",
                      "ten", "eleven", "twelve", "thirteen", "fourteen", "fifteen", "sixteen",
                      "seventeen", "eighteen", "nineteen"};
const char *tens[] = {"", "", "twenty", "thirty", "forty", "fifty", "sixty", "seventy", "eighty", "ninety"};

void below_thousand(int n)
{
    if (n >= 100) {
        printf("%s hundred", ones[n / 100]);
        n %= 100;
        if (n) printf(" ");
    }
    if (n >= 20) {
        printf("%s", tens[n / 10]);
        if (n % 10) printf("-%s", ones[n % 10]);
    } else if (n > 0) {
        printf("%s", ones[n]);
    }
}

int main(void)
{
    int amounts[] = {7, 42, 115, 999, 560};
    for (int i = 0; i < 5; i++) {
        printf("%4d: ", amounts[i]);
        below_thousand(amounts[i]);
        printf("\n");
    }
    return 0;
}
```

## Practice

1. Read 5 city names and print the longest and the shortest.
2. Sort names in case-insensitive order.
3. Extend example 3 to numbers up to 99,99,999 using the Indian system (thousand, lakh).
4. Store the names of the 12 months and print the months that have 31 days.

---

[⬅ Day 053](../Day-053-Classic-String-Problems/README.md) · [🏠 Home](../README.md) · [Day 055 ➡](../Day-055-Converting-Between-Strings-and-Numbers-sprintf-sscanf-atoi-and-strtol/README.md)
