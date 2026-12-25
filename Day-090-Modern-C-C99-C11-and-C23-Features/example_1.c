/* Day 090 · Modern C: C99, C11 and C23 Features
 * Designated initializers and compound literals
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

typedef struct { double x, y; } Point;
typedef struct { const char *name; int pins; double voltage; } Chip;

double area(Point a, Point b, Point c)
{
    double v = (a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y)) / 2;
    return v < 0 ? -v : v;
}

int sum(const int *a, int n) { int s = 0; for (int i = 0; i < n; i++) s += a[i]; return s; }

int main(void)
{
    Chip mcu = {.voltage = 3.3, .name = "STM32F103", .pins = 48};
    printf("%s: %d pins, %.1f V\n", mcu.name, mcu.pins, mcu.voltage);

    int lookup[8] = {[0] = 1, [3] = 9, [7] = 4};
    printf("lookup:");
    for (int i = 0; i < 8; i++) printf(" %d", lookup[i]);
    printf("\n");

    /* compound literals: unnamed temporary structs and arrays */
    printf("triangle area = %.1f\n", area((Point){0, 0}, (Point){4, 0}, (Point){0, 3}));
    printf("sum = %d\n", sum((int[]){5, 10, 15, 20}, 4));
    return 0;
}
