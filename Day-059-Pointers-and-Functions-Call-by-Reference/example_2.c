/* Day 059 · Pointers and Functions: Call by Reference
 * Returning pointers: valid and invalid cases
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

int *largest(int *a, int n)          /* OK: points into the caller's array */
{
    int *best = a;
    for (int i = 1; i < n; i++)
        if (a[i] > *best) best = &a[i];
    return best;
}

const char *status_text(int code)    /* OK: string literals live for the whole program */
{
    return code == 0 ? "OK" : code == 1 ? "WARNING" : "FAULT";
}

int *counter(void)                   /* OK: static variable survives the call */
{
    static int count = 0;
    count++;
    return &count;
}

/* NOT OK (do not do this):
int *bad(void) { int local = 5; return &local; }   // local is gone after the return
*/

int main(void)
{
    int temps[] = {31, 38, 35, 41, 29};
    int *hot = largest(temps, 5);
    *hot = 40;                                     /* we may even change it through the pointer */
    printf("hottest reading was corrected to %d\n", temps[3]);

    for (int c = 0; c < 3; c++)
        printf("status %d = %s\n", c, status_text(c));

    counter(); counter();
    printf("counter called %d times\n", *counter());
    return 0;
}
