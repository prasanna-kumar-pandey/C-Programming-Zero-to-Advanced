# Day 022 · Else-If Ladder and Nested if

_Control Flow_

## else-if ladder: choosing one of many
```c
if (percent >= 90)       grade = 'A';
else if (percent >= 75)  grade = 'B';
else if (percent >= 60)  grade = 'C';
else                     grade = 'F';
```
Conditions are checked **top to bottom**; the **first true** one runs and the rest are skipped. Order matters: put the most specific (highest) condition first.

## Nested if: an if inside another if
Use it when a second decision only makes sense after the first one:
```c
if (has_ticket) {
    if (age < 12) price = 50;
    else          price = 100;
}
```
Deep nesting is hard to read. Alternatives: combine conditions with `&&`, use an else-if ladder, or **return early**.

## Examples

### Example 1: Grade calculator with an else-if ladder  ([`example_1.c`](example_1.c))

```c
// Input: 78.5
#include <stdio.h>

int main(void)
{
    double percent;
    printf("Enter percentage: ");
    scanf("%lf", &percent);

    char grade;
    if (percent < 0 || percent > 100) {
        printf("\nInvalid percentage\n");
        return 1;
    } else if (percent >= 90) {
        grade = 'O';
    } else if (percent >= 80) {
        grade = 'A';
    } else if (percent >= 70) {
        grade = 'B';
    } else if (percent >= 60) {
        grade = 'C';
    } else if (percent >= 40) {
        grade = 'D';
    } else {
        grade = 'F';
    }
    printf("\nGrade: %c\n", grade);
    return 0;
}
```

### Example 2: Electricity bill with slab rates  ([`example_2.c`](example_2.c))

```c
// Input: 340
#include <stdio.h>

int main(void)
{
    int units;
    printf("Units consumed: ");
    scanf("%d", &units);

    double energy;
    if (units <= 100)
        energy = units * 3.50;
    else if (units <= 200)
        energy = 100 * 3.50 + (units - 100) * 4.50;
    else if (units <= 400)
        energy = 100 * 3.50 + 100 * 4.50 + (units - 200) * 6.00;
    else
        energy = 100 * 3.50 + 100 * 4.50 + 200 * 6.00 + (units - 400) * 7.50;

    double fixed = 80.0, duty = 0.05 * energy;
    printf("\nEnergy charge : %8.2f\n", energy);
    printf("Fixed charge  : %8.2f\n", fixed);
    printf("Duty (5%%)     : %8.2f\n", duty);
    printf("Total bill    : %8.2f\n", energy + fixed + duty);
    return 0;
}
```

### Example 3: Nested if: largest of three and a triangle type  ([`example_3.c`](example_3.c))

```c
// Input: 12 45 30
// Input: 5 5 8
#include <stdio.h>

int main(void)
{
    int a, b, c;
    printf("Three numbers: ");
    scanf("%d %d %d", &a, &b, &c);
    if (a >= b) {
        if (a >= c) printf("\nLargest: %d\n", a);
        else        printf("\nLargest: %d\n", c);
    } else {
        if (b >= c) printf("\nLargest: %d\n", b);
        else        printf("\nLargest: %d\n", c);
    }

    int x, y, z;
    printf("Sides of a triangle: ");
    scanf("%d %d %d", &x, &y, &z);
    if (x + y > z && y + z > x && x + z > y) {
        if (x == y && y == z)
            printf("\nEquilateral triangle\n");
        else if (x == y || y == z || x == z)
            printf("\nIsosceles triangle\n");
        else
            printf("\nScalene triangle\n");
    } else {
        printf("\nThese sides cannot form a triangle\n");
    }
    return 0;
}
```

## Practice

1. Income tax: 0% up to 4 lakh, 5% for 4–8 lakh, 10% for 8–12 lakh, 15% above (slab-wise). Compute the tax for any income.
2. Read a point (x, y) and print the quadrant or axis it lies on.
3. Read the three angles of a triangle and print whether it is acute, right or obtuse.
4. Read a character and classify it as uppercase, lowercase, digit or special symbol.

---

[⬅ Day 021](../Day-021-Decision-Making-if-and-if-else/README.md) · [🏠 Home](../README.md) · [Day 023 ➡](../Day-023-The-switch-Statement/README.md)
