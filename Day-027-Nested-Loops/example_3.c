/* Day 027 · Nested Loops
 * Searching combinations: Pythagorean triples and coin combinations
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

int main(void)
{
    printf("Pythagorean triples with sides up to 30:\n");
    for (int a = 1; a <= 30; a++)
        for (int b = a; b <= 30; b++)
            for (int c = b; c <= 30; c++)
                if (a * a + b * b == c * c)
                    printf("  (%d, %d, %d)\n", a, b, c);

    int ways = 0;
    for (int fives = 0; fives <= 4; fives++)          /* make Rs 20 from 5, 2 and 1 rupee coins */
        for (int twos = 0; twos <= 10; twos++) {
            int ones = 20 - 5 * fives - 2 * twos;
            if (ones >= 0)
                ways++;
        }
    printf("Ways to make Rs 20 with 5, 2 and 1 rupee coins: %d\n", ways);
    return 0;
}
