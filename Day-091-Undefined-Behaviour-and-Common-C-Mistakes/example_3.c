/* Day 091 · Undefined Behaviour and Common C Mistakes
 * Ten classic mistakes, all fixed
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <string.h>
#include <math.h>

int main(void)
{
    int x = 5;
    if (x == 5) printf("1. use == to compare, = assigns\n");

    int total = 0;
    for (int i = 0; i < 3; i++)           /* 2. no ';' right after for(...) */
        total += i;
    printf("2. total = %d\n", total);

    switch (x) { case 5: printf("3. break after each case\n"); break; default: break; }

    printf("4. average = %.2f (cast before dividing)\n", (double)7 / 2);

    char a[] = "hello", b[] = "hello";
    printf("5. strcmp for strings: %s\n", strcmp(a, b) == 0 ? "equal" : "different");

    char name[6];                           /* 6. room for the '\0' */
    strcpy(name, "Ravi1");
    printf("6. %s fits in %zu bytes\n", name, sizeof name);

    int arr[4] = {1, 2, 3, 4};
    for (int i = 0; i < 4; i++) { }         /* 7. i < n, not i <= n */
    printf("7. elements: %zu (sizeof array / sizeof element)\n", sizeof arr / sizeof arr[0]);

    double p = 0.1 + 0.2;
    printf("8. compare doubles with a tolerance: %s\n", fabs(p - 0.3) < 1e-9 ? "equal" : "different");

    unsigned u = 0;
    if (u > 0 && u - 1 < 10) { }            /* 9. u - 1 would wrap around to a huge number */
    printf("9. unsigned underflow avoided\n");

    int n;
    if (sscanf("42", "%d", &n) == 1)        /* 10. pass the address and check the result */
        printf("10. read %d\n", n);
    return 0;
}
