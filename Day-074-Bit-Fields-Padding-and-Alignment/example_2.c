/* Day 074 · Bit Fields, Padding and Alignment
 * Bit fields for a status register
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

struct MotorStatus {
    unsigned int running   : 1;
    unsigned int direction : 1;   /* 0 = forward, 1 = reverse */
    unsigned int speed     : 3;   /* speed level 0..7 */
    unsigned int fault     : 3;   /* fault code 0..7 */
};

void show(struct MotorStatus m)
{
    printf("running=%u direction=%s speed=%u fault=%u\n",
           m.running, m.direction ? "reverse" : "forward", m.speed, m.fault);
}

int main(void)
{
    struct MotorStatus m = {0};
    printf("sizeof(struct MotorStatus) = %zu bytes for 8 bits of data\n", sizeof m);
    show(m);
    m.running = 1;
    m.speed = 5;
    show(m);
    m.speed = 9;          /* too big for 3 bits: only the low 3 bits (1) are kept.
                             WARNING EXPECTED: gcc warns "changes value from 9 to 1" */
    m.direction = 1;
    show(m);
    return 0;
}
