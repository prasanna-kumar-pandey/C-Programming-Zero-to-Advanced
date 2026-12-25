# Day 006 · Variables: Declaration, Initialization and Assignment

_Basics_

## What is a variable?
A **variable** is a named location in memory that holds a value. Every variable has:
- a **name** (identifier), e.g. `marks`
- a **type**, which decides its size and what it can store, e.g. `int`
- a **value**, e.g. `85`
- an **address** in memory, e.g. `0x7ffd5a3c` (we use it with pointers later)

## Declaring and initializing
```c
int marks;              // declaration: memory reserved, value is garbage (unknown)!
marks = 85;             // assignment
int age = 20;           // declaration + initialization (best)
int a = 1, b = 2, c;    // several at once (c is uninitialized)
```

## Important rules
- **Declare before use.** Since C99 you can declare anywhere in a block (e.g. inside `for`).
- A **local variable that is not initialized contains garbage**. Reading it is undefined behaviour. Always initialize.
- **Global** variables (outside all functions) are automatically initialized to 0.
- A name can be declared only once in the same block.

## Lvalue and rvalue
`x = 10;` — the left side (`x`) must be a **modifiable location** (lvalue). `10 = x;` is an error.

## Swapping two variables
Use a third temporary variable (the safest way), or arithmetic/XOR tricks (interview favourite, but don't use them in real code).

## Examples

### Example 1: Declare, initialize, assign and print  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

int total_students;          /* global: automatically 0 */

int main(void)
{
    int marks = 85;          /* declaration with initialization */
    float percentage;        /* declaration only */
    char grade = 'A';

    percentage = marks / 100.0f * 100;   /* assignment */
    printf("Marks: %d\n", marks);
    printf("Percentage: %.1f\n", percentage);
    printf("Grade: %c\n", grade);
    printf("Global total_students starts at: %d\n", total_students);

    marks = marks + 5;       /* the old value is replaced */
    printf("Marks after grace: %d\n", marks);
    return 0;
}
```

### Example 2: Swapping two numbers (three ways)  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>

int main(void)
{
    int a = 10, b = 20;

    /* 1. with a temporary variable (recommended) */
    int temp = a;
    a = b;
    b = temp;
    printf("After swap 1: a = %d, b = %d\n", a, b);

    /* 2. with + and - (can overflow for big numbers) */
    a = a + b;
    b = a - b;
    a = a - b;
    printf("After swap 2: a = %d, b = %d\n", a, b);

    /* 3. with XOR (fails if both are the same variable) */
    a = a ^ b;
    b = a ^ b;
    a = a ^ b;
    printf("After swap 3: a = %d, b = %d\n", a, b);
    return 0;
}
```

### Example 3: Variables in a small calculation: electricity units  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

int main(void)
{
    int previous_reading = 5120;
    int current_reading = 5298;
    double rate_per_unit = 6.50;

    int units = current_reading - previous_reading;
    double bill = units * rate_per_unit;

    printf("Units consumed : %d\n", units);
    printf("Rate per unit  : Rs %.2f\n", rate_per_unit);
    printf("Bill amount    : Rs %.2f\n", bill);
    return 0;
}
```

## Practice

1. Declare variables for your roll number, CGPA and section letter, and print them.
2. Print an uninitialized local `int` (compile with `-Wall`). What warning do you get and why is it dangerous?
3. Rotate three variables: a → b → c → a.
4. Calculate the area and perimeter of a rectangle with length 12.5 and width 4.

---

[⬅ Day 005](../Day-005-Building-Blocks-Character-Set-Tokens-Keywords-Identifiers-and-Comments/README.md) · [🏠 Home](../README.md) · [Day 007 ➡](../Day-007-Data-Types-int-char-float-and-double/README.md)
