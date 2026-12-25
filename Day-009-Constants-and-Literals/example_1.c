/* Day 009 · Constants and Literals
 * Integer literals in different bases and suffixes
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

int main(void)
{
    int dec = 255, oct = 0377, hex = 0xFF;
    printf("255 in decimal, octal 0377 and hex 0xFF: %d %d %d\n", dec, oct, hex);
    printf("255 printed as octal: %o, hex: %x, HEX: %X, with prefix: %#x\n", dec, dec, dec, dec);
    printf("Careful: 010 is %d, not 10!\n", 010);

    printf("sizeof(100)   = %zu\n", sizeof(100));
    printf("sizeof(100LL) = %zu\n", sizeof(100LL));
    printf("sizeof(3.14)  = %zu (double)\n", sizeof(3.14));
    printf("sizeof(3.14f) = %zu (float)\n", sizeof(3.14f));
    printf("2.5e3 = %.1f, 1e-6 = %f\n", 2.5e3, 1e-6);
    printf("Character literals: %c %c %c\n", 'A', '\x42', '\103');
    return 0;
}
