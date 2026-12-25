# Day 095 · Static and Dynamic Libraries

_Preprocessor and Advanced C_

## What is a library?
A collection of compiled functions that many programs can use: the C standard library (libc), the math library (libm), or your own.

| | Static library | Dynamic (shared) library |
|---|---|---|
| File | `libname.a` (Linux/macOS), `.lib` (Windows) | `libname.so` (Linux), `.dylib` (macOS), `.dll` (Windows) |
| Linked | **copied into** the executable at build time | loaded **at run time** |
| Executable size | bigger | smaller |
| Update the library | rebuild every program | replace the library file |
| Needs the file at run time | no | yes |

## Building a static library (Linux/macOS/MSYS2)
```
gcc -c geometry.c units.c              # make object files
ar rcs libeng.a geometry.o units.o     # archive them
gcc main.c -L. -leng -o app -lm        # -L: where to look, -l: which library (libeng.a)
```

## Building a shared library (Linux)
```
gcc -fPIC -c geometry.c units.c
gcc -shared -o libeng.so geometry.o units.o
gcc main.c -L. -leng -o app -lm
LD_LIBRARY_PATH=. ./app                # tell the loader where to find libeng.so
```
On Windows (MinGW): `gcc -shared -o eng.dll geometry.o units.o -Wl,--out-implib,libeng.a`.

## Inspecting
`nm libeng.a` lists symbols, `ldd ./app` (Linux) lists the shared libraries a program needs, `ar t libeng.a` lists the object files.

## Examples

### The program that uses the library  ([`main.c`](main.c))

```c
// Compile: gcc main.c geometry.c units.c -o app -lm
// As a static library:       gcc -c geometry.c units.c && ar rcs libeng.a geometry.o units.o && gcc main.c -L. -leng -o app -lm
// As a shared library:       gcc -fPIC -c geometry.c units.c && gcc -shared -o libeng.so geometry.o units.o
//                            gcc main.c -L. -leng -o app -lm && LD_LIBRARY_PATH=. ./app
// Run: ./app
#include <stdio.h>
#include "eng.h"

int main(void)
{
    printf("library version %s\n", eng_version());
    printf("area of a conductor of radius 1.4 mm: %.2f mm^2\n", eng_circle_area(1.4));
    printf("10 kW = %.2f HP\n", eng_kw_to_hp(10));
    printf("230 V rms = %.2f V peak\n", eng_rms_to_peak(230));
    return 0;
}
```

### The library's public header  ([`eng.h`](eng.h))

```c
#ifndef ENG_H
#define ENG_H
const char *eng_version(void);
double eng_circle_area(double radius_mm);
double eng_kw_to_hp(double kw);
double eng_rms_to_peak(double rms);
#endif
```

### Library part 1  ([`geometry.c`](geometry.c))

```c
#include <math.h>
#include "eng.h"

const char *eng_version(void) { return "1.0.0"; }

double eng_circle_area(double radius_mm)
{
    return acos(-1.0) * radius_mm * radius_mm;
}
```

### Library part 2  ([`units.c`](units.c))

```c
#include <math.h>
#include "eng.h"

double eng_kw_to_hp(double kw)     { return kw * 1000.0 / 745.7; }
double eng_rms_to_peak(double rms) { return rms * sqrt(2.0); }
```

## Practice

1. Build the static library and run `nm libeng.a` and `ar t libeng.a`.
2. Build the shared library, then change `eng_version` to "1.0.1", rebuild only the library and run the old program again.
3. Turn your `mathutils` module from the Functions phase into a library.
4. Compare the size of a program linked statically (`gcc -static`) and dynamically.

---

[⬅ Day 094](../Day-094-Debugging-with-gdb-and-Printf-Debugging/README.md) · [🏠 Home](../README.md) · [Day 096 ➡](../Day-096-Introduction-to-Multithreading-with-pthreads/README.md)
