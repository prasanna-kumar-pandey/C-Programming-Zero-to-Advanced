# Day 002 · Setup: Installing a C Compiler and an Editor

_Introduction_

## What you need
1. A **compiler** that turns `.c` source files into a program: **GCC** (most common), **Clang**, or **MSVC** (Microsoft).
2. An **editor/IDE**: **VS Code** (recommended), Code::Blocks, Dev-C++, CLion, or any text editor.

## Windows
**Option A: MSYS2 + GCC (recommended)**
1. Install MSYS2 from msys2.org.
2. In the "MSYS2 UCRT64" terminal run: `pacman -S mingw-w64-ucrt-x86_64-gcc`
3. Add `C:\msys64\ucrt64\bin` to the Windows **PATH** environment variable.
4. Open a new Command Prompt and check: `gcc --version`

**Option B: Code::Blocks** — download the installer that includes **MinGW** ("codeblocks-xx.xxmingw-setup.exe"); compiler and IDE come together.

**Option C: WSL** (Windows Subsystem for Linux) — run `wsl --install`, then in Ubuntu: `sudo apt install build-essential gdb`.

## Linux (Ubuntu/Debian)
```
sudo apt update
sudo apt install build-essential gdb
gcc --version
```

## macOS
```
xcode-select --install      # installs clang, also callable as gcc
gcc --version
```

## VS Code setup
1. Install VS Code and the extension **"C/C++" (Microsoft)**; optionally **"Code Runner"**.
2. Open a folder, create `hello.c`, write code, save.
3. Open the terminal (Ctrl + \`) and compile/run with the commands below.

## Compile and run from the terminal
| Step | Linux / macOS | Windows (cmd) |
|------|---------------|---------------|
| Compile | `gcc hello.c -o hello` | `gcc hello.c -o hello.exe` |
| Run | `./hello` | `hello` |

Useful flags (use them always while learning):
```
gcc -std=c11 -Wall -Wextra -g hello.c -o hello -lm
```
- `-std=c11` follow the C11 standard
- `-Wall -Wextra` show warnings (warnings are bugs waiting to happen!)
- `-g` include debug information (for gdb)
- `-lm` link the math library (needed for `sqrt`, `pow`, … on Linux)
- `-O2` optimise for speed (for finished programs)

## Online compilers (no installation)
onlinegdb.com, programiz.com/c-programming/online-compiler, godbolt.org (shows assembly), replit.com.

## Examples

### Example 1: Check that your setup works  ([`example_1.c`](example_1.c))

```c
#include <stdio.h>

int main(void)
{
    printf("Compiler works!\n");
#ifdef __GNUC__
    printf("Compiled with GCC/Clang version %d.%d\n", __GNUC__, __GNUC_MINOR__);
#endif
    printf("C standard: %ld\n", __STDC_VERSION__);
    printf("Compiled on %s at %s\n", __DATE__, __TIME__);
    return 0;
}
```

### Example 2: A program that needs the math library (-lm)  ([`example_2.c`](example_2.c))

```c
// Compile: gcc example_2.c -o example_2 -lm
// Run: ./example_2
#include <stdio.h>
#include <math.h>

int main(void)
{
    double x = 2.0;
    printf("sqrt(%.1f) = %.6f\n", x, sqrt(x));
    printf("2 to the power 10 = %.0f\n", pow(2, 10));
    double pi = acos(-1.0);          /* M_PI is not part of standard C */
    printf("sin(90 degrees) = %.2f\n", sin(90 * pi / 180));
    return 0;
}
```

### Example 3: Warnings catch mistakes: compile this with -Wall  ([`example_3.c`](example_3.c))

```c
#include <stdio.h>

int main(void)
{
    int marks = 85;
    /* The line below is correct. Try changing %d to %f and compile with -Wall:
       gcc warns "format '%f' expects argument of type 'double', but argument 2 has type 'int'".
       Without -Wall the program would silently print garbage. */
    printf("Marks: %d\n", marks);

    /* Another classic: = instead of == inside if.  "if (marks = 100)" gives a warning
       "suggest parentheses around assignment used as truth value". */
    if (marks == 100)
        printf("Full marks!\n");
    else
        printf("Not full marks.\n");
    return 0;
}
```

## Practice

1. Install GCC and VS Code on your computer and run example 1.
2. Compile example 2 without `-lm` on Linux. What error do you get? (On Windows/macOS it may work without it.)
3. Try the `%f` mistake from example 3 with and without `-Wall` and compare.
4. Run a program in an online compiler and compare its output with your computer.

---

[⬅ Day 001](../Day-001-What-is-C-and-Why-Learn-It/README.md) · [🏠 Home](../README.md) · [Day 003 ➡](../Day-003-Your-First-Program-Structure-of-a-C-Program/README.md)
