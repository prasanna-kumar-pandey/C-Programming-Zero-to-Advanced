# Day 108 · C Theory Questions for Interviews and Exams

_Interview Preparation_

## Frequently asked questions (short answers)
1. **Difference between `malloc` and `calloc`?** malloc(size) gives uninitialized memory; calloc(n, size) gives zeroed memory and checks the multiplication.
2. **What is a dangling pointer?** A pointer to memory that was freed or went out of scope.
3. **What is a memory leak?** Allocated memory that is never freed and no longer reachable.
4. **Difference between `struct` and `union`?** A struct stores all members (size ≥ sum); a union shares one memory area (size = largest member).
5. **What is `static`?** Local: keeps its value between calls. Global/function: visible only in its file.
6. **`extern`?** Declares something defined in another file.
7. **`volatile`?** The value may change outside the program (hardware, ISR): don't optimise accesses.
8. **`const int *p` vs `int *const p`?** Pointer to constant data vs constant pointer.
9. **Call by value vs call by reference?** C passes copies; passing an address lets the function change the original.
10. **What is a NULL pointer? A void pointer? A wild pointer?** Points nowhere / generic pointer of any type / uninitialized pointer.
11. **Difference between `++i` and `i++`?** Value before or after incrementing.
12. **Macro vs inline function?** Text replacement without type checking vs a real function the compiler may expand.
13. **What happens before `main`?** The C runtime sets up the stack, initializes globals, then calls main.
14. **Stack vs heap?** Automatic, small, fast vs manual (malloc/free), large.
15. **`#include <>` vs `""`?** System directories first vs the current directory first.
16. **What is recursion? Its disadvantages?** A function calling itself; uses stack space and can be slow.
17. **`sizeof` vs `strlen`?** Compile-time size in bytes (including '\0' for arrays) vs run-time count of characters before '\0'.
18. **Why is `gets` dangerous?** No size limit → buffer overflow; removed in C11.
19. **What is an lvalue?** An expression that refers to a memory location (can appear on the left of `=`).
20. **Endianness?** Byte order in memory: little-endian stores the least significant byte first (x86, ARM usually).
21. **What is a segmentation fault?** Accessing memory the program may not access (NULL, freed, out of range, read-only).
22. **`break` vs `continue`?** Leave the loop vs skip to the next iteration.
23. **Can `main` be called recursively?** Yes in C (not in C++), but it is rarely sensible.
24. **What is a function pointer used for?** Callbacks (qsort), dispatch tables, plug-in behaviour.
25. **Storage classes?** auto, register, static, extern.

The example programs below demonstrate several of these answers.

## Examples

### Example 1: Demonstrating malloc vs calloc, sizeof vs strlen, and endianness  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    int *c = calloc(4, sizeof *c);
    if (!c) return 1;
    printf("calloc gives zeros: %d %d %d %d\n", c[0], c[1], c[2], c[3]);
    free(c);

    char name[20] = "Kurukshetra";
    printf("sizeof name = %zu, strlen(name) = %zu\n", sizeof name, strlen(name));

    unsigned int x = 1;
    printf("this machine is %s-endian\n", *(unsigned char *)&x == 1 ? "little" : "big");

    struct S { char a; int b; };
    union U { char a; int b; };
    printf("struct size %zu, union size %zu\n", sizeof(struct S), sizeof(union U));
    return 0;
}
```

### Example 2: Recursive main and what runs around main  ([`example_2.c`](example_2.c))

```c
#include <stdio.h>
#include <stdlib.h>

int global_initialized = 7;            /* set up before main runs */

void at_end(void) { printf("atexit: runs after main returns\n"); }

int main(void)
{
    static int depth = 0;
    if (depth == 0) {
        atexit(at_end);
        printf("global_initialized is already %d when main starts\n", global_initialized);
    }
    if (depth < 3) {
        printf("main called with depth %d\n", depth);
        depth++;
        main();                       /* legal in C (not in C++) */
    }
    return 0;
}
```

## Practice

1. Write a one-line answer for each of the 25 questions from memory, then compare.
2. Explain, with a small program, the difference between a wild pointer and a NULL pointer.
3. What is the output of `printf("%d", sizeof(char) + sizeof('a'));` in C? Why?
4. Why is `void main()` considered wrong?

---

[⬅ Day 107](../Day-107-Tricky-C-Output-Questions-Explained/README.md) · [🏠 Home](../README.md) · [Day 109 ➡](../Day-109-Coding-Interview-Questions-in-C-Solved/README.md)
