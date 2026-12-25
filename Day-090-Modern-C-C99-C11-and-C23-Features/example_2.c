/* Day 090 · Modern C: C99, C11 and C23 Features
 * _Static_assert, _Generic and a flexible array member
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

_Static_assert(sizeof(uint32_t) == 4, "uint32_t must be 4 bytes");

#define TYPE_NAME(x) _Generic((x), \
    int: "int", double: "double", float: "float", char *: "char *", default: "other")

#define ABS(x) _Generic((x), int: abs_i, double: abs_d)(x)
static int abs_i(int v) { return v < 0 ? -v : v; }
static double abs_d(double v) { return v < 0 ? -v : v; }

typedef struct {
    int length;
    char text[];            /* flexible array member: must be last */
} Message;

Message *message_new(const char *s)
{
    int len = (int)strlen(s);
    Message *m = malloc(sizeof *m + len + 1);    /* header and text in one block */
    if (!m) return NULL;
    m->length = len;
    memcpy(m->text, s, len + 1);
    return m;
}

int main(void)
{
    int i = 3; double d = 2.5; float f = 1.0f; char *s = "hi";
    printf("%s %s %s %s\n", TYPE_NAME(i), TYPE_NAME(d), TYPE_NAME(f), TYPE_NAME(s));
    printf("ABS(-7) = %d, ABS(-2.25) = %.2f\n", ABS(-7), ABS(-2.25));

    Message *m = message_new("Breaker CB-2 closed");
    if (m) {
        printf("message of %d chars: %s (struct header only %zu bytes)\n", m->length, m->text, sizeof(Message));
        free(m);
    }
    return 0;
}
