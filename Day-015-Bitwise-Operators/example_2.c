/* Day 015 · Bitwise Operators
 * Setting, clearing, toggling and checking bits (a relay control register)
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

#define RELAY_PUMP   0      /* bit numbers in the control register */
#define RELAY_FAN    1
#define RELAY_LIGHT  2
#define RELAY_HEATER 3

void show(unsigned char reg)
{
    printf("register = 0x%02X : pump=%d fan=%d light=%d heater=%d\n", reg,
           (reg >> RELAY_PUMP) & 1, (reg >> RELAY_FAN) & 1,
           (reg >> RELAY_LIGHT) & 1, (reg >> RELAY_HEATER) & 1);
}

int main(void)
{
    unsigned char control = 0;
    show(control);

    control |= (1u << RELAY_PUMP) | (1u << RELAY_LIGHT);   /* switch ON pump and light */
    show(control);

    control ^= (1u << RELAY_FAN);                           /* toggle fan */
    show(control);

    control &= (unsigned char)~(1u << RELAY_PUMP);          /* switch OFF pump */
    show(control);

    if (control & (1u << RELAY_LIGHT))
        printf("The light is ON\n");
    return 0;
}
