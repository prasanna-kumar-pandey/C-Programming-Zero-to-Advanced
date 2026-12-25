/* Day 095 · Static and Dynamic Libraries
 * The program that uses the library
 */
// Compile: gcc main.c geometry.c units.c -o app -lm
// As a static library:       gcc -c geometry.c units.c && ar rcs libeng.a geometry.o units.o && gcc main.c -L. -leng -o app -lm
// As a shared library:       gcc -fPIC -c geometry.c units.c && gcc -shared -o libeng.so geometry.o units.o
//                            gcc main.c -L. -leng -o app -lm && LD_LIBRARY_PATH=. ./app
// Run: ./app
#include <stdio.h>
#include "eng.h"

int main(void)
{
    printf("library version %s\n", eng_version());
    printf("area of a conductor of radius 1.4 mm: %.2f mm^2\n", eng_circle_area(1.4));
    printf("10 kW = %.2f HP\n", eng_kw_to_hp(10));
    printf("230 V rms = %.2f V peak\n", eng_rms_to_peak(230));
    return 0;
}
