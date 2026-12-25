/* Day 051 · Writing Your Own String Functions
 * my_strlen, my_strcpy, my_strcat and my_strcmp
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

size_t my_strlen(const char *s)
{
    size_t n = 0;
    while (s[n] != '\0')
        n++;
    return n;
}

void my_strcpy(char *dst, const char *src)
{
    int i = 0;
    while (src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';                 /* don't forget the terminator */
}

void my_strcat(char *dst, const char *src)
{
    my_strcpy(dst + my_strlen(dst), src);   /* copy to the end of dst */
}

int my_strcmp(const char *a, const char *b)
{
    int i = 0;
    while (a[i] != '\0' && a[i] == b[i])
        i++;
    return (unsigned char)a[i] - (unsigned char)b[i];
}

int main(void)
{
    char buf[50];
    my_strcpy(buf, "Micro");
    my_strcat(buf, "grid");
    printf("buf = %s, length = %zu\n", buf, my_strlen(buf));
    printf("my_strcmp(\"abc\", \"abd\") = %d\n", my_strcmp("abc", "abd"));
    printf("my_strcmp(\"abc\", \"abc\") = %d\n", my_strcmp("abc", "abc"));
    printf("my_strcmp(\"b\", \"abc\") = %d\n", my_strcmp("b", "abc"));
    return 0;
}
