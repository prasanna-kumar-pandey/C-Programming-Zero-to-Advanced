/* Day 035 · Storage Classes: auto, register, static and extern — The file with the definitions used by example 2 */
#include <stdio.h>

int sample_rate_hz = 1000;               /* definition: memory is allocated here */
const char *device_name = "Energy Meter EM-01";

static int print_count = 0;              /* static global: private to this file */

static void print_header(void)           /* static function: private to this file */
{
    printf("== settings (printed %d times) ==\n", ++print_count);
}

void print_settings(void)
{
    print_header();
    printf("device: %s, sample rate: %d Hz\n", device_name, sample_rate_hz);
}
