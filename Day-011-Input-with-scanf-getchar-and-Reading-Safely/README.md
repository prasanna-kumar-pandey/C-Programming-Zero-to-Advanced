# Day 011 · Input with scanf, getchar and Reading Safely

_Basics_

## scanf
`scanf("format", &var1, &var2, ...)` reads input from the keyboard (standard input).
- Pass the **address** of the variable: `&marks`. (For a string/char array, no `&`: the array name is already an address.)
- `%d` int, `%f` **float**, `%lf` **double** (in scanf the l matters!), `%c` char, `%s` one word (stops at a space).
- `scanf` **returns the number of items read successfully**. Check it to detect bad input: `if (scanf("%d", &n) != 1) ...`
- Several values can be separated by spaces or new lines: `scanf("%d %d", &a, &b);`

## The newline trap with %c
After `scanf("%d", &n)` the Enter key (`'\n'`) is still waiting in the input. A following `scanf("%c", &ch)` reads that `'\n'`. Fix: put a **space before %c**: `scanf(" %c", &ch);` (skips white space).

## Other input functions
| Function | Reads |
|----------|-------|
| `getchar()` | one character (returns `int`, `EOF` at the end) |
| `fgets(buf, size, stdin)` | a whole line, **safely** (never more than size−1 chars) |
| `gets()` | removed from C11: never use it (buffer overflow) |

## Safe pattern for real programs
Read a whole line with `fgets`, then convert with `sscanf` or `strtol`. This avoids leftover input and lets you reject bad input (covered in the Strings phase).

## Examples

### Example 1: Reading numbers and checking scanf's return value  ([`example_1.c`](example_1.c))

```c
// Input: 12 7.5
#include <stdio.h>

int main(void)
{
    int quantity;
    double price;

    printf("Enter quantity and price: ");
    if (scanf("%d %lf", &quantity, &price) != 2) {
        printf("Invalid input!\n");
        return 1;
    }
    printf("\nQuantity = %d, Price = %.2f\n", quantity, price);
    printf("Total    = %.2f\n", quantity * price);
    return 0;
}
```

### Example 2: The newline trap with %c and how to fix it  ([`example_2.c`](example_2.c))

```c
// Input: 21
// Input: Y
// Input: Asha
#include <stdio.h>

int main(void)
{
    int age;
    char answer;
    char name[30];

    printf("Age: ");
    scanf("%d", &age);

    printf("Are you a student (Y/N)? ");
    scanf(" %c", &answer);           /* the space skips the leftover '\n' */

    printf("First name: ");
    scanf("%29s", name);             /* no & for arrays; 29 = max chars, protects the array */

    printf("\n%s is %d years old, student: %c\n", name, age, answer);
    return 0;
}
```

### Example 3: Counting characters with getchar until end of input  ([`example_3.c`](example_3.c))

```c
// Input: Hello C
// Input: Good morning
#include <stdio.h>

int main(void)
{
    int c, chars = 0, lines = 0, spaces = 0;

    /* getchar returns EOF (Ctrl+D on Linux/macOS, Ctrl+Z then Enter on Windows) at the end */
    while ((c = getchar()) != EOF) {
        chars++;
        if (c == '\n') lines++;
        if (c == ' ')  spaces++;
    }
    printf("Characters: %d, lines: %d, spaces: %d\n", chars, lines, spaces);
    return 0;
}
```

## Practice

1. Read the length and breadth of a room in metres and print the area and the cost of tiles at Rs 450 per square metre.
2. Read a character and print its ASCII value.
3. Read 3 numbers and print their sum and average. Print an error if the user types letters.
4. Remove the space in `scanf(" %c", ...)` in example 2 and observe the bug.

---

[⬅ Day 010](../Day-010-Output-with-printf-Format-Specifiers-Width-and-Precision/README.md) · [🏠 Home](../README.md) · [Day 012 ➡](../Day-012-Arithmetic-Operators-Integer-Division-and-Modulus/README.md)
