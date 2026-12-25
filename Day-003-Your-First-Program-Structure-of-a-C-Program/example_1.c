/* Day 003 · Your First Program: Structure of a C Program
 * Hello World with the full program structure
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
/*
 * Program : Welcome message
 * Author  : Prasanna Kumar Pandey
 * Purpose : show the structure of a C program
 */
#include <stdio.h>              /* preprocessor directive */

#define COLLEGE "NIT Kurukshetra"   /* a constant */

void greet(void);               /* function prototype (declaration) */

int main(void)
{
    printf("Hello, World!\n");
    greet();                    /* call a user-defined function */
    return 0;
}

void greet(void)                /* function definition */
{
    printf("Welcome to C programming at %s.\n", COLLEGE);
}
