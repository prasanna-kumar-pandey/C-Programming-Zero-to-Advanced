/* Day 069 · Arrays of Structures and Nested Structures
 * Nested structures: employee with dates and an address
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

struct Date { int d, m, y; };
struct Address { char city[20]; char state[20]; int pin; };
struct Employee {
    int id;
    char name[25];
    struct Date dob;
    struct Date joined;
    struct Address addr;
    double salary;
};

int years_between(struct Date a, struct Date b)
{
    int years = b.y - a.y;
    if (b.m < a.m || (b.m == a.m && b.d < a.d)) years--;
    return years;
}

int main(void)
{
    struct Employee e = {
        .id = 7, .name = "Ritu Sharma",
        .dob = {14, 8, 1990}, .joined = {1, 7, 2018},
        .addr = {"Kurukshetra", "Haryana", 136119},
        .salary = 85000
    };
    struct Date today = {26, 11, 2025};

    printf("%s (id %d)\n", e.name, e.id);
    printf("born %02d/%02d/%d, age %d\n", e.dob.d, e.dob.m, e.dob.y, years_between(e.dob, today));
    printf("joined %02d/%02d/%d, service %d years\n", e.joined.d, e.joined.m, e.joined.y, years_between(e.joined, today));
    printf("lives in %s, %s - %d\n", e.addr.city, e.addr.state, e.addr.pin);
    return 0;
}
