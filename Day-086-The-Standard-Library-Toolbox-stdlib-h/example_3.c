/* Day 086 · The Standard Library Toolbox: stdlib.h
 * bsearch on a sorted table of structs
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { const char *symbol; const char *name; double value; } Constant;

int by_symbol(const void *a, const void *b)
{
    return strcmp(((const Constant *)a)->symbol, ((const Constant *)b)->symbol);
}

int main(void)
{
    Constant table[] = {
        {"c", "speed of light (m/s)", 2.99792458e8},
        {"e", "elementary charge (C)", 1.602176634e-19},
        {"eps0", "vacuum permittivity (F/m)", 8.8541878128e-12},
        {"h", "Planck constant (J s)", 6.62607015e-34},
        {"k", "Boltzmann constant (J/K)", 1.380649e-23},
        {"mu0", "vacuum permeability (H/m)", 1.25663706212e-6},
    };
    size_t n = sizeof table / sizeof table[0];
    qsort(table, n, sizeof table[0], by_symbol);       /* bsearch needs sorted data */

    const char *wanted[] = {"h", "mu0", "g"};
    for (int i = 0; i < 3; i++) {
        Constant key = {wanted[i], NULL, 0};
        const Constant *c = bsearch(&key, table, n, sizeof table[0], by_symbol);
        if (c) printf("%-5s %-28s %.6e\n", c->symbol, c->name, c->value);
        else   printf("%-5s not in the table\n", wanted[i]);
    }
    return 0;
}
