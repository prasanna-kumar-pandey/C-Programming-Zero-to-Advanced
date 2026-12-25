/* Day 055 · Converting Between Strings and Numbers: sprintf, sscanf, atoi and strtol
 * snprintf: numbers to strings, padding and building file names
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <string.h>

int main(void)
{
    char buf[40];

    snprintf(buf, sizeof buf, "%d", 2025);
    printf("int to string: \"%s\" (length %zu)\n", buf, strlen(buf));

    snprintf(buf, sizeof buf, "%.3f", 3.14159265);
    printf("double to string: \"%s\"\n", buf);

    for (int day = 1; day <= 3; day++) {
        char filename[32];
        snprintf(filename, sizeof filename, "readings_%04d_%02d.csv", 2025, day);
        printf("file: %s\n", filename);
    }

    /* reverse a number by converting it to text */
    long n = 987654321;
    snprintf(buf, sizeof buf, "%ld", n);
    int len = (int)strlen(buf);
    for (int i = 0; i < len / 2; i++) { char t = buf[i]; buf[i] = buf[len - 1 - i]; buf[len - 1 - i] = t; }
    printf("%ld reversed as text: %s\n", n, buf);
    return 0;
}
