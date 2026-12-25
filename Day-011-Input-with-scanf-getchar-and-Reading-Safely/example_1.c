/* Day 011 · Input with scanf, getchar and Reading Safely
 * Reading numbers and checking scanf's return value
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
// Input: 12 7.5
#include <stdio.h>

int main(void)
{
    int quantity;
    double price;

    printf("Enter quantity and price: ");
    if (scanf("%d %lf", &quantity, &price) != 2) {
        printf("Invalid input!\n");
        return 1;
    }
    printf("\nQuantity = %d, Price = %.2f\n", quantity, price);
    printf("Total    = %.2f\n", quantity * price);
    return 0;
}
