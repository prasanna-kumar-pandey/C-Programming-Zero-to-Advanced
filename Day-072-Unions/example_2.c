/* Day 072 · Unions
 * A tagged union: values of different types in one array
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>

typedef enum { T_INT, T_DOUBLE, T_TEXT } Type;

typedef struct {
    const char *name;
    Type type;                  /* the "tag" says which member is valid */
    union {
        int i;
        double d;
        const char *text;
    } value;
} Setting;

void print_setting(const Setting *s)
{
    printf("%-14s = ", s->name);
    switch (s->type) {
    case T_INT:    printf("%d\n", s->value.i); break;
    case T_DOUBLE: printf("%.3f\n", s->value.d); break;
    case T_TEXT:   printf("\"%s\"\n", s->value.text); break;
    }
}

int main(void)
{
    Setting cfg[] = {
        {"baud_rate", T_INT, {.i = 9600}},
        {"ct_ratio", T_DOUBLE, {.d = 200.0 / 5}},
        {"meter_name", T_TEXT, {.text = "EM-Hostel-2"}},
        {"sample_ms", T_INT, {.i = 500}},
    };
    for (int k = 0; k < 4; k++) print_setting(&cfg[k]);
    printf("each setting takes %zu bytes\n", sizeof(Setting));
    return 0;
}
