/* Day 050 · The String Library: string.h
 * Safe copying with snprintf, strncpy pitfalls, and memset
 * Compile: gcc example_3.c -o example_3 -lm
 * Run:     ./example_3      (Windows: example_3.exe)
 */
#include <stdio.h>
#include <string.h>

int main(void)
{
    char small[8];

    /* strncpy does NOT add '\0' when the source is too long */
    strncpy(small, "Kurukshetra", sizeof small);
    small[sizeof small - 1] = '\0';                 /* so add it yourself */
    printf("strncpy + manual terminator: %s\n", small);

    /* snprintf always terminates and tells you the length it wanted.
       WARNING EXPECTED: gcc even warns at compile time that the text will be cut. */
    int needed = snprintf(small, sizeof small, "%s", "Kurukshetra");
    printf("snprintf stored \"%s\" (needed %d chars, so it was cut)\n", small, needed);

    char id[32];
    snprintf(id, sizeof id, "EE-%04d-%s", 62, "B");  /* building strings safely */
    printf("student id: %s\n", id);

    char buffer[16];
    memset(buffer, '*', sizeof buffer - 1);          /* fill with stars */
    buffer[sizeof buffer - 1] = '\0';
    printf("memset: %s\n", buffer);

    char data[] = "123456789";
    memmove(data + 2, data, 5);                      /* overlapping copy: use memmove */
    printf("memmove: %s\n", data);
    return 0;
}
