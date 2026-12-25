# Day 001 · What is C and Why Learn It

_Introduction_

## C in one paragraph
**C** is a general-purpose, compiled programming language created at **Bell Labs in 1972** to write the UNIX operating system. It is small, fast and close to the hardware: you control memory yourself with pointers, and a C program turns into machine code that runs directly on the processor.

## Where C is used today
- **Operating systems**: Linux, Windows and macOS kernels are mostly C
- **Embedded systems**: microcontrollers in cars, washing machines, smart meters, Arduino, ESP32, PLC firmware
- **Compilers and interpreters**: Python (CPython), PHP and Ruby are written in C
- **Databases**: MySQL, PostgreSQL, SQLite, Redis
- **Networking, drivers, games engines, scientific libraries** (NumPy's core, BLAS, LAPACK)

## Why learn C first (or at all)?
1. You learn **how computers really work**: memory, addresses, the stack and the heap.
2. Most languages (C++, Java, C#, JavaScript, Go) borrow C's **syntax**, so learning them later is easy.
3. C is asked in **GATE, campus placements and interviews** (pointers, memory, output questions).
4. It is the language of **embedded and electrical/electronics engineering**.

## Versions (standards)
| Standard | Year | Highlights |
|----------|------|-----------|
| Traditional C | 1978 | the language as described in the first C book |
| C89 / C90 (ANSI C) | 1989 | first official standard |
| **C99** | 1999 | `//` comments, `long long`, `bool`, variable declarations anywhere, VLAs |
| **C11** | 2011 | `_Static_assert`, threads, anonymous structs, `_Generic` |
| C17 | 2018 | bug fixes of C11 |
| C23 | 2024 | `true`/`false` keywords, `nullptr`, `typeof`, binary literals `0b1010` |

This course uses **C11** (it works with any modern compiler) and mentions newer features where useful.

## Features of C
Fast, portable (same code compiles on many machines), structured (functions), small set of keywords (only 32 in C89), rich operators, low-level access (pointers, bits), large standard library.

## How to use this course
- One topic per day. Read the notes, **type** the examples yourself (don't copy-paste), run them, then solve the practice questions.
- Each example file starts with the exact command to compile and run it.
- Lines like `// Input: 5 7` show sample keyboard input for that program.

## Examples

### Example 1: The smallest C program that prints something  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

int main(void)
{
    printf("Hello, C!\n");
    return 0;
}
```

### Example 2: C is fast: adding numbers from 1 to 100 million  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <time.h>

int main(void)
{
    clock_t start = clock();

    long long sum = 0;
    for (long long i = 1; i <= 100000000LL; i++)
        sum += i;

    double seconds = (double)(clock() - start) / CLOCKS_PER_SEC;
    printf("Sum = %lld\n", sum);
    printf("Time taken: %.3f seconds\n", seconds);
    return 0;
}
```

### Example 3: A peek at what is coming: variables, a loop and a function  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

/* A function that returns the square of a number */
int square(int x)
{
    return x * x;
}

int main(void)
{
    printf("Number  Square\n");
    for (int n = 1; n <= 5; n++)
        printf("%6d  %6d\n", n, square(n));
    return 0;
}
```

## Practice

1. Write a program that prints your name, college and branch on three separate lines.
2. Find out which C standard your compiler uses by default (`gcc -dM -E - < /dev/null | grep STDC_VERSION` on Linux/macOS).
3. List five devices around you that most likely run C code.
4. Change example 2 to add numbers up to 1 billion. How long does it take?

---

[🏠 Home](../README.md) · [Day 002 ➡](../Day-002-Setup-Installing-a-C-Compiler-and-an-Editor/README.md)
