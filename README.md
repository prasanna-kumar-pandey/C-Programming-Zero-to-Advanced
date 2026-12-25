![C course cover: 109 bytes of a C program in memory with a pointer](images/cover.png)

# 🔤 C Programming: Zero to Advanced (Day-wise)

**109 days · 329 source files**

A complete, day-by-day C course: from your first `printf` to pointers, dynamic memory, structures, files, the preprocessor, bit manipulation, multi-file programs, Makefiles, debugging, data structures in C and interview questions. Every topic has notes, 2 to 3 worked examples and practice questions.

## 🛠️ Setup (Day 2 explains every step)
1. Install a C compiler: **GCC** (Linux: `sudo apt install build-essential`, Windows: MSYS2/MinGW or Code::Blocks, macOS: `xcode-select --install`).
2. Install an editor: **VS Code** with the C/C++ extension (or Code::Blocks / any editor).
3. Clone this repo: `git clone https://github.com/prasanna-kumar-pandey/C-Programming-Zero-to-Advanced.git`
4. Start at **[Day 001](Day-001-What-is-C-and-Why-Learn-It/README.md)**.

## ▶️ Running an example
Every `.c` file starts with the command to build and run it:
```
gcc example_1.c -o example_1 -lm
./example_1            # Windows: example_1.exe
```
While learning, add warnings and debug info: `gcc -std=c11 -Wall -Wextra -g example_1.c -o example_1 -lm`.

Some files contain lines like these (they are normal comments):
- `// Input: 5 7` — sample keyboard input to type when the program asks for it
- `// Compile: gcc main.c utils.c -o app` — programs made of several files
- `// Run: ./example_1 data.txt` — command-line arguments

### ✅ Tested code
Every program in this repo was compiled with `gcc -std=c11 -Wall -Wextra` (zero warnings) and run with the sample input under **AddressSanitizer** and **UndefinedBehaviorSanitizer**, which catch memory errors, leaks and undefined behaviour. Programs that demonstrate a mistake on purpose say so in a comment.

## 🎯 Phases

| Phase | What you learn |
|-------|----------------|
| **Introduction** | History and uses of C, installing GCC and VS Code, program structure, the build process, tokens and keywords |
| **Basics** | Variables, data types and modifiers, constants, `printf`/`scanf`, operators of every kind, precedence, type conversion, `math.h` |
| **Control Flow** | `if`/`else`, `switch`, `while`, `do-while`, `for`, nested loops, `break`/`continue`/`goto`, pattern and number programs |
| **Functions** | Declaration and definition, parameters, scope, storage classes, recursion, multi-file programs and header files |
| **Arrays** | 1D and 2D arrays, matrices, arrays with functions, searching and sorting algorithms |
| **Strings** | Character arrays, safe input, `string.h`, writing your own string functions, `ctype.h`, arrays of strings |
| **Pointers** | Addresses, pointer arithmetic, pointers with arrays, functions and strings, double pointers, function pointers, `void*`, `const` |
| **Dynamic Memory** | `malloc`, `calloc`, `realloc`, `free`, dynamic arrays and matrices, memory layout, leaks and Valgrind |
| **Structures, Unions & Enums** | `struct`, nested and arrays of structs, `typedef`, `union`, `enum`, bit fields, padding and alignment |
| **File Handling** | Text and binary files, `fseek`/`ftell`, error handling, CSV processing |
| **Preprocessor & Advanced C** | Macros, conditional compilation, command-line arguments, variadic functions, `stdlib.h`, `time.h`, bit manipulation, C99/C11 features, undefined behaviour, Makefiles, gdb, libraries |
| **Data Structures in C** | Linked lists, stacks, queues, trees, BST, heaps, hash tables, graphs |
| **Interview Preparation** | Classic C output questions and coding questions with answers |

## 👤 Author

**Prasanna Kumar Pandey**, PhD Scholar (Electrical Engineering, Artificial Neural Networks), NIT Kurukshetra · GitHub: [@prasanna-kumar-pandey](https://github.com/prasanna-kumar-pandey) · LinkedIn: [prasanna-kumar-pandey](https://www.linkedin.com/in/prasanna-kumar-pandey)

More from me: [Python](https://github.com/prasanna-kumar-pandey/Python-Zero-to-Advanced) · [Machine Learning](https://github.com/prasanna-kumar-pandey/Machine-Learning-Zero-to-Advanced) · [MATLAB](https://github.com/prasanna-kumar-pandey/MATLAB-Zero-to-Advanced) · [SQL](https://github.com/prasanna-kumar-pandey/SQL-Zero-to-Advanced) · [C++](https://github.com/prasanna-kumar-pandey/CPP-Zero-to-Advanced) · [Java](https://github.com/prasanna-kumar-pandey/Java-Zero-to-Advanced) · [DSA with Java](https://github.com/prasanna-kumar-pandey/DSA-with-Java) · [AgentML Studio](https://github.com/prasanna-kumar-pandey/AgentML-Studio)

If this course helps you, please ⭐ star the repo and share it!

# 📅 Day-wise Contents

## Introduction (Day 1 – Day 5)

_What C is and why it matters, installing a compiler, your first program, how a C program is built (preprocess, compile, assemble, link), and the building blocks of C code._

| Day | Topic | Files |
|-----|-------|-------|
| 001 | [What is C and Why Learn It](Day-001-What-is-C-and-Why-Learn-It/README.md) | 3 |
| 002 | [Setup: Installing a C Compiler and an Editor](Day-002-Setup-Installing-a-C-Compiler-and-an-Editor/README.md) | 3 |
| 003 | [Your First Program: Structure of a C Program](Day-003-Your-First-Program-Structure-of-a-C-Program/README.md) | 3 |
| 004 | [How a C Program is Built: Preprocessing, Compiling, Assembling, Linking](Day-004-How-a-C-Program-is-Built-Preprocessing-Compiling-Assembling-Linking/README.md) | 4 |
| 005 | [Building Blocks: Character Set, Tokens, Keywords, Identifiers and Comments](Day-005-Building-Blocks-Character-Set-Tokens-Keywords-Identifiers-and-Comments/README.md) | 3 |

## Basics (Day 6 – Day 20)

_Variables, data types and modifiers, constants, formatted output with printf and input with scanf, all operators, precedence, type conversion and the math library._

| Day | Topic | Files |
|-----|-------|-------|
| 006 | [Variables: Declaration, Initialization and Assignment](Day-006-Variables-Declaration-Initialization-and-Assignment/README.md) | 3 |
| 007 | [Data Types: int, char, float and double](Day-007-Data-Types-int-char-float-and-double/README.md) | 3 |
| 008 | [Type Modifiers: short, long, signed, unsigned and Fixed-Width Types](Day-008-Type-Modifiers-short-long-signed-unsigned-and-Fixed-Width-Types/README.md) | 3 |
| 009 | [Constants and Literals](Day-009-Constants-and-Literals/README.md) | 3 |
| 010 | [Output with printf: Format Specifiers, Width and Precision](Day-010-Output-with-printf-Format-Specifiers-Width-and-Precision/README.md) | 3 |
| 011 | [Input with scanf, getchar and Reading Safely](Day-011-Input-with-scanf-getchar-and-Reading-Safely/README.md) | 3 |
| 012 | [Arithmetic Operators, Integer Division and Modulus](Day-012-Arithmetic-Operators-Integer-Division-and-Modulus/README.md) | 3 |
| 013 | [Relational and Logical Operators](Day-013-Relational-and-Logical-Operators/README.md) | 3 |
| 014 | [Assignment, Increment and Decrement Operators](Day-014-Assignment-Increment-and-Decrement-Operators/README.md) | 3 |
| 015 | [Bitwise Operators](Day-015-Bitwise-Operators/README.md) | 3 |
| 016 | [Conditional, Comma, sizeof and Other Operators](Day-016-Conditional-Comma-sizeof-and-Other-Operators/README.md) | 3 |
| 017 | [Operator Precedence and Associativity](Day-017-Operator-Precedence-and-Associativity/README.md) | 3 |
| 018 | [Type Conversion and Type Casting](Day-018-Type-Conversion-and-Type-Casting/README.md) | 3 |
| 019 | [The Math Library: math.h](Day-019-The-Math-Library-math-h/README.md) | 3 |
| 020 | [Practice Day: Simple Programs with Input, Output and Operators](Day-020-Practice-Day-Simple-Programs-with-Input-Output-and-Operators/README.md) | 3 |

## Control Flow (Day 21 – Day 31)

_Decisions with if, else-if and switch, loops with while, do-while and for, nested loops, break, continue and goto, and the classic pattern and number programs._

| Day | Topic | Files |
|-----|-------|-------|
| 021 | [Decision Making: if and if-else](Day-021-Decision-Making-if-and-if-else/README.md) | 3 |
| 022 | [Else-If Ladder and Nested if](Day-022-Else-If-Ladder-and-Nested-if/README.md) | 3 |
| 023 | [The switch Statement](Day-023-The-switch-Statement/README.md) | 3 |
| 024 | [The while Loop](Day-024-The-while-Loop/README.md) | 3 |
| 025 | [The do-while Loop](Day-025-The-do-while-Loop/README.md) | 3 |
| 026 | [The for Loop](Day-026-The-for-Loop/README.md) | 3 |
| 027 | [Nested Loops](Day-027-Nested-Loops/README.md) | 3 |
| 028 | [Jump Statements: break, continue and goto](Day-028-Jump-Statements-break-continue-and-goto/README.md) | 3 |
| 029 | [Pattern Programs](Day-029-Pattern-Programs/README.md) | 3 |
| 030 | [Number Programs: Prime, Armstrong, Perfect, Fibonacci, GCD and LCM](Day-030-Number-Programs-Prime-Armstrong-Perfect-Fibonacci-GCD-and-LCM/README.md) | 3 |
| 031 | [Practice Day: Menu-Driven Programs and Games with Loops](Day-031-Practice-Day-Menu-Driven-Programs-and-Games-with-Loops/README.md) | 3 |

## Functions (Day 32 – Day 38)

_Writing and calling functions, parameters and return values, call by value, scope and lifetime, storage classes, recursion, and splitting a program into several files with header files._

| Day | Topic | Files |
|-----|-------|-------|
| 032 | [Functions: Definition, Declaration and Calling](Day-032-Functions-Definition-Declaration-and-Calling/README.md) | 3 |
| 033 | [Parameters, Arguments and Call by Value](Day-033-Parameters-Arguments-and-Call-by-Value/README.md) | 3 |
| 034 | [Scope and Lifetime of Variables](Day-034-Scope-and-Lifetime-of-Variables/README.md) | 3 |
| 035 | [Storage Classes: auto, register, static and extern](Day-035-Storage-Classes-auto-register-static-and-extern/README.md) | 4 |
| 036 | [Recursion: Functions that Call Themselves](Day-036-Recursion-Functions-that-Call-Themselves/README.md) | 3 |
| 037 | [Recursion Problems: Tower of Hanoi, Ackermann and Backtracking](Day-037-Recursion-Problems-Tower-of-Hanoi-Ackermann-and-Backtracking/README.md) | 3 |
| 038 | [Multi-File Programs and Header Files](Day-038-Multi-File-Programs-and-Header-Files/README.md) | 3 |

## Arrays (Day 39 – Day 47)

_One-dimensional and two-dimensional arrays, array operations, passing arrays to functions, matrices, searching (linear, binary) and sorting (bubble, selection, insertion, merge, quick, counting), and classic array problems._

| Day | Topic | Files |
|-----|-------|-------|
| 039 | [Arrays: Declaration, Initialization and Indexing](Day-039-Arrays-Declaration-Initialization-and-Indexing/README.md) | 3 |
| 040 | [Array Operations: Traverse, Max, Min, Reverse, Insert and Delete](Day-040-Array-Operations-Traverse-Max-Min-Reverse-Insert-and-Delete/README.md) | 3 |
| 041 | [Arrays and Functions](Day-041-Arrays-and-Functions/README.md) | 3 |
| 042 | [Two-Dimensional Arrays and Matrices](Day-042-Two-Dimensional-Arrays-and-Matrices/README.md) | 3 |
| 043 | [Matrix Operations](Day-043-Matrix-Operations/README.md) | 3 |
| 044 | [Searching: Linear Search and Binary Search](Day-044-Searching-Linear-Search-and-Binary-Search/README.md) | 3 |
| 045 | [Sorting I: Bubble Sort, Selection Sort and Insertion Sort](Day-045-Sorting-I-Bubble-Sort-Selection-Sort-and-Insertion-Sort/README.md) | 3 |
| 046 | [Sorting II: Merge Sort, Quick Sort, Counting Sort and qsort](Day-046-Sorting-II-Merge-Sort-Quick-Sort-Counting-Sort-and-qsort/README.md) | 3 |
| 047 | [Classic Array Problems](Day-047-Classic-Array-Problems/README.md) | 3 |

## Strings (Day 48 – Day 55)

_Character arrays and the null terminator, safe string input, the string.h library, writing your own string functions, ctype.h, classic string problems, arrays of strings and converting between strings and numbers._

| Day | Topic | Files |
|-----|-------|-------|
| 048 | [Strings: Character Arrays and the Null Terminator](Day-048-Strings-Character-Arrays-and-the-Null-Terminator/README.md) | 3 |
| 049 | [Reading Strings Safely: scanf, fgets and getchar](Day-049-Reading-Strings-Safely-scanf-fgets-and-getchar/README.md) | 3 |
| 050 | [The String Library: string.h](Day-050-The-String-Library-string-h/README.md) | 3 |
| 051 | [Writing Your Own String Functions](Day-051-Writing-Your-Own-String-Functions/README.md) | 3 |
| 052 | [Character Functions: ctype.h](Day-052-Character-Functions-ctype-h/README.md) | 3 |
| 053 | [Classic String Problems](Day-053-Classic-String-Problems/README.md) | 3 |
| 054 | [Arrays of Strings](Day-054-Arrays-of-Strings/README.md) | 3 |
| 055 | [Converting Between Strings and Numbers: sprintf, sscanf, atoi and strtol](Day-055-Converting-Between-Strings-and-Numbers-sprintf-sscanf-atoi-and-strtol/README.md) | 3 |

## Pointers (Day 56 – Day 63)

_Addresses and pointer variables, pointer arithmetic, pointers with arrays, functions and strings, pointers to pointers, arrays of pointers, function pointers and callbacks, void pointers, const pointers and the common pointer bugs._

| Day | Topic | Files |
|-----|-------|-------|
| 056 | [Pointers: Addresses, & and *](Day-056-Pointers-Addresses-and/README.md) | 3 |
| 057 | [Pointer Arithmetic](Day-057-Pointer-Arithmetic/README.md) | 3 |
| 058 | [Pointers and Arrays](Day-058-Pointers-and-Arrays/README.md) | 3 |
| 059 | [Pointers and Functions: Call by Reference](Day-059-Pointers-and-Functions-Call-by-Reference/README.md) | 3 |
| 060 | [Pointers and Strings](Day-060-Pointers-and-Strings/README.md) | 3 |
| 061 | [Pointers to Pointers, Arrays of Pointers and Pointers to Arrays](Day-061-Pointers-to-Pointers-Arrays-of-Pointers-and-Pointers-to-Arrays/README.md) | 3 |
| 062 | [Function Pointers and Callbacks](Day-062-Function-Pointers-and-Callbacks/README.md) | 3 |
| 063 | [void Pointers, const Pointers and Common Pointer Bugs](Day-063-void-Pointers-const-Pointers-and-Common-Pointer-Bugs/README.md) | 3 |

## Dynamic Memory (Day 64 – Day 67)

_Allocating memory at run time with malloc, calloc and realloc, freeing it, dynamic arrays and matrices, the memory layout of a program, and finding leaks and memory errors._

| Day | Topic | Files |
|-----|-------|-------|
| 064 | [Dynamic Memory: malloc and free](Day-064-Dynamic-Memory-malloc-and-free/README.md) | 3 |
| 065 | [calloc, realloc and Growing Arrays](Day-065-calloc-realloc-and-Growing-Arrays/README.md) | 3 |
| 066 | [Dynamic 2D Arrays and Arrays of Strings](Day-066-Dynamic-2D-Arrays-and-Arrays-of-Strings/README.md) | 3 |
| 067 | [Memory Layout, Memory Leaks and Debugging Memory Errors](Day-067-Memory-Layout-Memory-Leaks-and-Debugging-Memory-Errors/README.md) | 3 |

## Structures, Unions and Enums (Day 68 – Day 74)

_Grouping data with struct, arrays of structures, nested structures, structures with pointers and functions, typedef, unions, enumerations, bit fields, padding and alignment._

| Day | Topic | Files |
|-----|-------|-------|
| 068 | [Structures: Grouping Related Data](Day-068-Structures-Grouping-Related-Data/README.md) | 3 |
| 069 | [Arrays of Structures and Nested Structures](Day-069-Arrays-of-Structures-and-Nested-Structures/README.md) | 3 |
| 070 | [Structures with Pointers and Functions](Day-070-Structures-with-Pointers-and-Functions/README.md) | 3 |
| 071 | [typedef: Creating Type Aliases](Day-071-typedef-Creating-Type-Aliases/README.md) | 3 |
| 072 | [Unions](Day-072-Unions/README.md) | 3 |
| 073 | [Enumerations: enum](Day-073-Enumerations-enum/README.md) | 3 |
| 074 | [Bit Fields, Padding and Alignment](Day-074-Bit-Fields-Padding-and-Alignment/README.md) | 3 |

## File Handling (Day 75 – Day 81)

_Opening and closing files, text and binary modes, reading and writing characters, lines and formatted data, binary records, random access with fseek, error handling and processing CSV files._

| Day | Topic | Files |
|-----|-------|-------|
| 075 | [Files: fopen, fclose and File Modes](Day-075-Files-fopen-fclose-and-File-Modes/README.md) | 3 |
| 076 | [Reading and Writing Characters and Lines](Day-076-Reading-and-Writing-Characters-and-Lines/README.md) | 3 |
| 077 | [Formatted File I/O: fprintf and fscanf](Day-077-Formatted-File-I-O-fprintf-and-fscanf/README.md) | 3 |
| 078 | [Binary Files: fwrite and fread](Day-078-Binary-Files-fwrite-and-fread/README.md) | 3 |
| 079 | [Random Access: fseek, ftell and rewind](Day-079-Random-Access-fseek-ftell-and-rewind/README.md) | 3 |
| 080 | [File Error Handling and Command-Line File Tools](Day-080-File-Error-Handling-and-Command-Line-File-Tools/README.md) | 3 |
| 081 | [Practice Day: Processing a CSV Data File](Day-081-Practice-Day-Processing-a-CSV-Data-File/README.md) | 2 |

## Preprocessor and Advanced C (Day 82 – Day 96)

_Macros and conditional compilation, command-line arguments, variadic functions, stdlib.h and time.h, advanced bit manipulation, type qualifiers, modern C features, undefined behaviour, error handling, Makefiles, debugging with gdb, libraries and threads._

| Day | Topic | Files |
|-----|-------|-------|
| 082 | [Preprocessor Macros: #define, Function-like Macros, # and ##](Day-082-Preprocessor-Macros-define-Function-like-Macros-and/README.md) | 3 |
| 083 | [Conditional Compilation, Include Guards and Predefined Macros](Day-083-Conditional-Compilation-Include-Guards-and-Predefined-Macros/README.md) | 3 |
| 084 | [Command-Line Arguments: argc and argv](Day-084-Command-Line-Arguments-argc-and-argv/README.md) | 3 |
| 085 | [Variadic Functions: stdarg.h](Day-085-Variadic-Functions-stdarg-h/README.md) | 3 |
| 086 | [The Standard Library Toolbox: stdlib.h](Day-086-The-Standard-Library-Toolbox-stdlib-h/README.md) | 3 |
| 087 | [Date and Time: time.h](Day-087-Date-and-Time-time-h/README.md) | 3 |
| 088 | [Advanced Bit Manipulation for Embedded Systems](Day-088-Advanced-Bit-Manipulation-for-Embedded-Systems/README.md) | 3 |
| 089 | [Type Qualifiers and inline: const, volatile, restrict](Day-089-Type-Qualifiers-and-inline-const-volatile-restrict/README.md) | 3 |
| 090 | [Modern C: C99, C11 and C23 Features](Day-090-Modern-C-C99-C11-and-C23-Features/README.md) | 3 |
| 091 | [Undefined Behaviour and Common C Mistakes](Day-091-Undefined-Behaviour-and-Common-C-Mistakes/README.md) | 3 |
| 092 | [Error Handling Patterns: errno, assert, Return Codes and setjmp](Day-092-Error-Handling-Patterns-errno-assert-Return-Codes-and-setjmp/README.md) | 3 |
| 093 | [Building Projects with Make and Makefiles](Day-093-Building-Projects-with-Make-and-Makefiles/README.md) | 6 |
| 094 | [Debugging with gdb and Printf Debugging](Day-094-Debugging-with-gdb-and-Printf-Debugging/README.md) | 3 |
| 095 | [Static and Dynamic Libraries](Day-095-Static-and-Dynamic-Libraries/README.md) | 4 |
| 096 | [Introduction to Multithreading with pthreads](Day-096-Introduction-to-Multithreading-with-pthreads/README.md) | 3 |

## Data Structures in C (Day 97 – Day 106)

_Complexity analysis, linked lists (singly, doubly, circular), stacks, queues, binary trees and binary search trees, heaps and priority queues, hash tables and graphs with BFS, DFS and shortest paths._

| Day | Topic | Files |
|-----|-------|-------|
| 097 | [Complexity Analysis: Big-O Notation](Day-097-Complexity-Analysis-Big-O-Notation/README.md) | 2 |
| 098 | [Singly Linked Lists: Creating, Inserting and Traversing](Day-098-Singly-Linked-Lists-Creating-Inserting-and-Traversing/README.md) | 3 |
| 099 | [Linked List Operations: Delete, Reverse, Middle, Cycle and Merge](Day-099-Linked-List-Operations-Delete-Reverse-Middle-Cycle-and-Merge/README.md) | 3 |
| 100 | [Doubly Linked Lists and Circular Linked Lists](Day-100-Doubly-Linked-Lists-and-Circular-Linked-Lists/README.md) | 3 |
| 101 | [Stacks: Array and Linked Implementations and Applications](Day-101-Stacks-Array-and-Linked-Implementations-and-Applications/README.md) | 3 |
| 102 | [Queues: Circular Queue, Linked Queue and Deque](Day-102-Queues-Circular-Queue-Linked-Queue-and-Deque/README.md) | 3 |
| 103 | [Binary Trees and Binary Search Trees](Day-103-Binary-Trees-and-Binary-Search-Trees/README.md) | 3 |
| 104 | [Heaps, Priority Queues and Heap Sort](Day-104-Heaps-Priority-Queues-and-Heap-Sort/README.md) | 3 |
| 105 | [Hash Tables](Day-105-Hash-Tables/README.md) | 3 |
| 106 | [Graphs: Representation, BFS, DFS and Shortest Paths](Day-106-Graphs-Representation-BFS-DFS-and-Shortest-Paths/README.md) | 3 |

## Interview Preparation (Day 107 – Day 109)

_The C output questions, theory questions and coding questions that come up again and again in placements, GATE and interviews, with explained answers._

| Day | Topic | Files |
|-----|-------|-------|
| 107 | [Tricky C Output Questions Explained](Day-107-Tricky-C-Output-Questions-Explained/README.md) | 2 |
| 108 | [C Theory Questions for Interviews and Exams](Day-108-C-Theory-Questions-for-Interviews-and-Exams/README.md) | 2 |
| 109 | [Coding Interview Questions in C (Solved)](Day-109-Coding-Interview-Questions-in-C-Solved/README.md) | 3 |

---

Made with ❤️ by **Prasanna Kumar Pandey** · [github.com/prasanna-kumar-pandey](https://github.com/prasanna-kumar-pandey)
