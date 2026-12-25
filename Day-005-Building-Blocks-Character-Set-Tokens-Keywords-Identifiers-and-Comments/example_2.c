/* Day 005 · Building Blocks: Character Set, Tokens, Keywords, Identifiers and Comments
 * Counting tokens and using comments well
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

int main(void)
{
    // Tokens in the next line: int, voltage, =, 230, ;  -> 5 tokens
    int voltage = 230;

    /* Ohm's law: I = V / R.
       We use a double so that the division keeps decimals. */
    double resistance = 46.0;
    double current = voltage / resistance;

    printf("Current = %.2f A\n", current);   // prints 5.00
    return 0;
}
