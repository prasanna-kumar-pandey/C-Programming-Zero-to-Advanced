/* Day 063 · void Pointers, const Pointers and Common Pointer Bugs
 * void pointers: one function for many types
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>
#include <string.h>

void print_value(const void *p, char type)
{
    switch (type) {
    case 'i': printf("int    %d\n", *(const int *)p); break;
    case 'd': printf("double %.3f\n", *(const double *)p); break;
    case 'c': printf("char   %c\n", *(const char *)p); break;
    case 's': printf("string %s\n", (const char *)p); break;
    }
}

void swap_any(void *a, void *b, size_t size)     /* works for any type */
{
    unsigned char tmp[64];
    if (size > sizeof tmp) return;
    memcpy(tmp, a, size);
    memcpy(a, b, size);
    memcpy(b, tmp, size);
}

int main(void)
{
    int i = 42; double d = 3.142; char c = 'Q';
    print_value(&i, 'i');
    print_value(&d, 'd');
    print_value(&c, 'c');
    print_value("hello", 's');

    double x = 1.5, y = 9.75;
    swap_any(&x, &y, sizeof x);
    printf("after swap_any: x = %.2f, y = %.2f\n", x, y);

    void *vp = &i;
    int *ip = vp;                     /* void* converts to any object pointer without a cast in C */
    printf("through void*: %d\n", *ip);
    return 0;
}
