/* Day 077 · Formatted File I/O: fprintf and fscanf
 * Saving and loading student records as text
 * Compile: gcc example_1.c -o example_1 -lm
 * Run:     ./example_1      (Windows: example_1.exe)
 */
#include <stdio.h>

struct Student { int roll; char name[30]; double cgpa; };

int main(void)
{
    struct Student out[] = {{1, "Aarav", 8.4}, {2, "Bhavya", 9.2}, {3, "Charvi", 7.6}, {4, "Dhruv", 8.9}};

    FILE *fp = fopen("students.txt", "w");
    if (!fp) { perror("students.txt"); return 1; }
    for (int i = 0; i < 4; i++)
        fprintf(fp, "%d %s %.2f\n", out[i].roll, out[i].name, out[i].cgpa);
    fclose(fp);

    struct Student in[10];
    int n = 0;
    fp = fopen("students.txt", "r");
    if (!fp) { perror("students.txt"); return 1; }
    while (n < 10 && fscanf(fp, "%d %29s %lf", &in[n].roll, in[n].name, &in[n].cgpa) == 3)
        n++;
    fclose(fp);

    double sum = 0;
    for (int i = 0; i < n; i++) {
        printf("%d %-8s %.2f\n", in[i].roll, in[i].name, in[i].cgpa);
        sum += in[i].cgpa;
    }
    printf("%d records loaded, average CGPA %.2f\n", n, sum / n);
    remove("students.txt");
    return 0;
}
