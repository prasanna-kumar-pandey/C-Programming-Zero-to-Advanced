/* Day 035 · Storage Classes: auto, register, static and extern
 * extern: sharing a variable between two files
 */
// Compile: gcc example_2.c settings.c -o example_2
// Run: ./example_2
#include <stdio.h>

extern int sample_rate_hz;          /* defined in settings.c */
extern const char *device_name;
void print_settings(void);          /* defined in settings.c */

int main(void)
{
    print_settings();
    sample_rate_hz = 2000;          /* change the shared variable */
    printf("main changed the rate to %d Hz\n", sample_rate_hz);
    print_settings();
    return 0;
}
