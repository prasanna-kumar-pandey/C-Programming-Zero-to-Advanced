/* Day 038 · Multi-File Programs and Header Files — The header: the interface of the module */
#ifndef MATHUTILS_H            /* include guard */
#define MATHUTILS_H

#define MATHUTILS_VERSION "1.0"

extern int mu_calls;           /* defined in mathutils.c */

unsigned long long mu_factorial(int n);
int mu_is_prime(int n);
int mu_gcd(int a, int b);
double mu_mean(const double values[], int count);

#endif /* MATHUTILS_H */
