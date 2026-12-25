/* Day 082 · Preprocessor Macros: #define, Function-like Macros, # and ##
 * Stringizing, token pasting and do-while(0)
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

#define SHOW_INT(expr) printf(#expr " = %d\n", (expr))
#define SHOW_DBL(expr) printf(#expr " = %.4f\n", (expr))
#define MAKE_GETTER(name) int get_##name(void) { return name; }
#define SWAP(type, a, b) do { type tmp_ = (a); (a) = (b); (b) = tmp_; } while (0)

int voltage = 230, current = 12;
MAKE_GETTER(voltage)            /* creates int get_voltage(void) */
MAKE_GETTER(current)            /* creates int get_current(void) */

int main(void)
{
    int a = 7, b = 3;
    SHOW_INT(a + b);
    SHOW_INT(a * b - 1);
    SHOW_DBL(1.0 / 3);
    printf("get_voltage() = %d, get_current() = %d\n", get_voltage(), get_current());

    if (a > b)
        SWAP(int, a, b);        /* safe in an if/else thanks to do { } while (0) */
    else
        printf("no swap\n");
    printf("after SWAP: a = %d, b = %d\n", a, b);
    return 0;
}
