/* Day 041 · Arrays and Functions
 * sizeof inside a function is NOT the array size
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

void wrong_size(int a[])
{
    /* a is really a pointer here: sizeof gives the pointer size */
    printf("inside the function sizeof a = %zu (size of a pointer)\n", sizeof(int *));
    (void)a;
}

int main(void)
{
    int data[50];
    printf("in main sizeof data = %zu, elements = %zu\n", sizeof data, sizeof data / sizeof data[0]);
    wrong_size(data);
    printf("So always pass the number of elements as a separate parameter.\n");
    return 0;
}
