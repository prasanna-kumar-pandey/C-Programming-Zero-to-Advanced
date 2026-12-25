/* Day 054 · Arrays of Strings
 * A word lookup table: month names, number to words
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>

const char *ones[] = {"", "one", "two", "three", "four", "five", "six", "seven", "eight", "nine",
                      "ten", "eleven", "twelve", "thirteen", "fourteen", "fifteen", "sixteen",
                      "seventeen", "eighteen", "nineteen"};
const char *tens[] = {"", "", "twenty", "thirty", "forty", "fifty", "sixty", "seventy", "eighty", "ninety"};

void below_thousand(int n)
{
    if (n >= 100) {
        printf("%s hundred", ones[n / 100]);
        n %= 100;
        if (n) printf(" ");
    }
    if (n >= 20) {
        printf("%s", tens[n / 10]);
        if (n % 10) printf("-%s", ones[n % 10]);
    } else if (n > 0) {
        printf("%s", ones[n]);
    }
}

int main(void)
{
    int amounts[] = {7, 42, 115, 999, 560};
    for (int i = 0; i < 5; i++) {
        printf("%4d: ", amounts[i]);
        below_thousand(amounts[i]);
        printf("\n");
    }
    return 0;
}
