# C Preprocessor – Custom Preprocessing Tool

## 1. Project Overview

This project implements a basic C preprocessor named `mypreprocessor` using the C programming language.

The tool accepts a C source file as a command-line argument, processes it, and generates a preprocessed output file with the `.i` extension.

## 2. Features

- **Comment Removal**
  - Removes single-line comments (`//`).
  - Removes multi-line comments (`/* ... */`).
  - Preserves comment-like text inside string and character literals.

- **File Inclusion**
  - Processes `#include` directives.
  - Inserts the contents of the specified header file into the output.

- **Macro Substitution**
  - Supports object-like macros.
  - Supports basic function-like macros.
  - Replaces macro usages with their corresponding definitions.

## 3. Project Structure

```text
PREPROCESSOR/
│
├── main.c
├── preprocessor.h
│
├── comment_removal.c
├── comment_removal.h
│
├── file_inclusion.c
├── file_inclusion.h
│
├── macro_handler.c
├── macro_handler.h
│
├── Makefile
└── README.md
```

## 4. Compilation

Make sure GCC and GNU Make are installed.

### Windows (MinGW-w64)

Build the project:

```bash
mingw32-make
```

Clean generated build files:

```bash
mingw32-make clean
```

### Linux

Build the project:

```bash
make
```

Clean generated build files:

```bash
make clean
```

## 5. Execution

Run the executable by providing a C source filename as a command-line argument.

### Windows

```bash
./mypreprocessor.exe input.c
```

### Linux

```bash
./mypreprocessor input.c
```

The generated output will be:

```text
input.i
```

## 6. Technologies Used

- Programming Language: C
- Compiler: GCC
- Windows Toolchain: MinGW-w64
- Build Automation: GNU Make
- Editor: Visual Studio Code

## 7. Learning Outcomes

- Dynamic memory allocation
- Pointers and string manipulation
- File handling in C
- Modular programming
- Command-line argument handling
- Basic C preprocessing techniques
- Makefile-based project compilation

## 8. Limitations

This project implements a basic subset of C preprocessing functionality. It does not aim to provide complete compatibility with the standard C preprocessor.

The following advanced features are not implemented:

- Conditional compilation (`#if`, `#ifdef`, `#ifndef`)
- Recursive macro expansion
- System header search paths
- Circular include detection
- Advanced macro operators such as stringification (`#`) and token pasting (`##`)

Header files are resolved using the paths supplied to the preprocessor; standard system include directories are not searched automatically.

## 9. Author

Developed as a C programming project to understand the internal working of basic preprocessing operations.